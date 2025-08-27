from typing import List

import json

from app.config.dev_eui_list import DEV_EUI_LIST
from app.repository.cache import CACHE
from app.repository.connection_set import CONNECTION_SET
from app.schemas.uplink import UplinkRequest
from app.schemas.downlink import DownlinkResponse
from app.schemas.node_info import NodeInfo
from app.utils.downlink import downlink_to_device


# Business logic of the node routers.


class NodeService:
    # The variable for distinguishing whether a timeout occurs.
    is_after_timeout: bool = False
    

    # The function that processes the uplink data from the bridge.
    def uplink_from_node(self, uplink: UplinkRequest) -> None:
        # If it is after timeout, do not process the uplink data of a node,
        # because the node will switch to LoRa mesh network.
        if NodeService.is_after_timeout:
            return None

        # Parse pdu of the uplink and get sensor data.
        temperature: int = int(uplink.pdu[0:2], 16)
        humidity: int = int(uplink.pdu[2:4], 16)

        # Save a node information to the cache.
        node_info: NodeInfo = NodeInfo(devEui=uplink.devEui, isLoRaWANConnect=True, rssiLoRaWAN=uplink.rssi,
                                       temperature=temperature, humidity=humidity)
        CACHE.set_node_info(node_info)

        # Save a device EUI to the connection set.
        CONNECTION_SET.add(uplink.devEui)
        return None


    # The function that downlinks to LoRaWAN-connected nodes.
    def downlink_to_connected_nodes(self, pdu: str) -> List[DownlinkResponse]:
        downlink_response_list: List[DownlinkResponse] = []

        # Downlink to all LoRaWAN-connected nodes.
        for dev_eui in CONNECTION_SET:
            downlink_response_list.append(json.loads(downlink_to_device(dev_eui, pdu).text))
        
        return downlink_response_list


    # The function that shows node information saved in the cache.        
    def show_node_uplink_data(self) -> List[NodeInfo]:
        node_info_list: List[NodeInfo] = []

        # Get node information of all nodes from the cache.
        for dev_eui in DEV_EUI_LIST:
            node_info: NodeInfo = CACHE.get_node_info(dev_eui)
            node_info_list.append(node_info)

        return node_info_list
