from typing import Set, Union

import os
import asyncio

from dotenv import load_dotenv

from app.config.dev_eui_list import DEV_EUI_LIST
from app.repository.cache import CACHE
from app.repository.connection_set import CONNECTION_SET
from app.schemas.uplink import UplinkRequest
from app.schemas.node_info import NodeInfo
from app.schemas.downlink import DownlinkResponse
from app.utils.downlink import downlink_to_device
from app.services.node import NodeService


# Business logic of the bridge routers.


# Downlink PDU (command to nodes)
# SWITCH: switch the network from LoRaWAN to LoRa mesh network.
# SUCCESS: the server succeeded to get data of all nodes, so go to deep sleep mode.
SWITCH: str = "00"
SUCCESS: str = "01"


class BridgeService:
    # The variable for distinguishing whether the timer has started
    # due to the first uplink of the bridge.
    is_timer_start:bool = False


    # A function that is executed when a timeout occurs.
    async def timeout_handler(self) -> None:
        # If there is any LoRaWAN-disconnected nodes,
        # downlink to LoRaWAN-connected nodes to switch the network to LoRa mesh network.
        if len(CONNECTION_SET) < len(DEV_EUI_LIST):
            NodeService().downlink_to_connected_nodes(SWITCH)

            for dev_eui in CONNECTION_SET:
                node: NodeInfo = CACHE.get_node_info(dev_eui)
                node.isLoRaWANConnect = False
                node.isLoRaMeshConnect = True
                CACHE.set_node_info(node)
        
        # If all nodes succeed to connect to the server using LoRaWAN,
        # downlink to all nodes to go to the deep sleep mode.
        else:
            NodeService().downlink_to_connected_nodes(SUCCESS)

        # After timeout, the server downlinks the number of LoRaWAN-unconnected nodes to the bridge.
        self.downlink_to_bridge()
        NodeService.is_after_timeout = True
        return None


    # The asynchronous timer of the server.
    async def timer(self, seconds: int) -> None:
        await asyncio.sleep(seconds)
        await self.timeout_handler()
        return None
    

    # The function that processes the uplink data from the bridge.
    async def uplink_from_bridge(self, uplink: UplinkRequest) -> Union[DownlinkResponse, None]:
        # Get the total number of nodes that the bridge sent.
        total_node_count: int = int(uplink.pdu[0:2], 16)

        # Process the uplink data from the bridge only after timeout.
        # The total_node_count before timeout is more than the number of real nodes.
        if total_node_count > len(DEV_EUI_LIST):
            # If the timer is not started, start the timer
            if not BridgeService.is_timer_start:
                BridgeService.is_timer_start = True
                loop: asyncio.AbstractEventLoop = asyncio.get_event_loop()
                loop.create_task(self.timer(120))
            return None

        # If the total_node_count is less than the number of real nodes,
        # it means the bridge collected the data using LoRa mesh network after timeout
        # and uplinked to the server.
        else:
            # Parse the data of each node.
            # The data of each node consists of 8 characters.
            for node_count in range(2, total_node_count*8+2, 8):
                # Get device EUI.
                dev_address: int = int(uplink.pdu[node_count:node_count+2], 16) - 1
                dev_eui: str = DEV_EUI_LIST[dev_address]

                # Get sensor data.
                temperature: int = int(uplink.pdu[node_count+2:node_count+4], 16)
                humidity: int = int(uplink.pdu[node_count+4:node_count+6], 16)
                rssi: int = 0 - int(uplink.pdu[node_count+6:node_count+8], 16)

                # If the node has never been connected to LoRaWAN,
                # save whole data of the node to the cache.
                if dev_eui not in CONNECTION_SET:
                    node_info: NodeInfo = NodeInfo(devEui=dev_eui, isLoRaMeshConnect=True, rssiLoRaMesh=rssi,
                                                temperature=temperature, humidity=humidity)
                    CACHE.set_node_info(node_info)
                
                # If the node has been connected to LoRaWAN,
                # save only the RSSI of LoRa mesh network to the cache.
                else: 
                    node_info: NodeInfo = CACHE.get_node_info(dev_eui)
                    node_info.rssiLoRaMesh = rssi
                    CACHE.set_node_info(node_info)

                # Save the device EUI in the connection set.
                CONNECTION_SET.add(dev_eui)

            # Downlink the number of unconnected nodes to the bridge.
            return self.downlink_to_bridge()


    # The function for downlinking to the bridge.
    def downlink_to_bridge(self) -> DownlinkResponse:
        # Get the set of unconnected nodes.
        unconnection_set: Set = set(DEV_EUI_LIST) - CONNECTION_SET

        # Make a pdu includes the number of unconnected nodes.
        # Use the format specifier '02x' to pad the number of unconnected nodes with two digits.
        pdu: str = format(len(unconnection_set), '02x')
        
        # Downlink the pdu to the bridge.
        load_dotenv()
        return downlink_to_device(os.environ.get("BRIDGE"), pdu).json()
