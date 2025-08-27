from typing import Dict, Union

from app.schemas.node_info import NodeInfo
from app.config.dev_eui_list import DEV_EUI_LIST


# Internal cache is used for managing a node information.

class Cache:
    # The cache is key-value structure.
    # A key is a device EUI of node.
    # A value is an object of NodeInfo class.
    cache: Dict[str, NodeInfo] = {}


    # Constructor of Cache class.
    # Save a initial information of each node, which is only contained a device EUI.
    def __init__(self) -> None:
        self.clear()
        return None


    # Get a node information from the cache.
    # Return a node information using a given device EUI as a key.
    def get_node_info(self, dev_eui: str) -> Union[NodeInfo, None]:
        if dev_eui in self.cache:
            return self.cache[dev_eui]
        return None


    # Save a node information to the cache.
    def set_node_info(self, node_info: NodeInfo) -> None:
        self.cache[node_info.devEui] = node_info
        return None
    

    # Initialize the cache.
    # Save a initial information of each node, which is only contained a device EUI.
    def clear(self) -> None:
        for dev_eui in DEV_EUI_LIST:
            self.set_node_info(NodeInfo(devEui=dev_eui))
        return None


# Cache object for saving node information.
# It is an actual variable that other codes include and use.
CACHE: Cache = Cache()
