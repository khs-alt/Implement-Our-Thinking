from typing import Union

from pydantic import BaseModel


# Data format for managing a node information.
# devEui: a device EUI of a node.
# isLoRaWANConnect: a boolean value about whether a node succeeds to uplink data using LoRaWAN.
# isLoRaMeshConnect: a boolean value about whether a current network mode of a node is LoRa mesh network.
# rssiLoRaWAN: RSSI of LoRaWAN gateway which got the uplink data from a node.
# rssiLoRaMesh: RSSI of a node which is received the data from this node in LoRa mesh network.
# temperature, humidity: the data node sent.
class NodeInfo(BaseModel):
    devEui:             str
    isLoRaWANConnect:   bool = False
    isLoRaMeshConnect:  bool = False
    rssiLoRaWAN:        Union[int, None] = None
    rssiLoRaMesh:       Union[int, None] = None
    temperature:        Union[int, None] = None
    humidity:           Union[int, None] = None
