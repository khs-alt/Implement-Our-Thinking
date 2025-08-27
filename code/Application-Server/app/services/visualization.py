from pyvis.network import Network

from app.config.dev_eui_list import DEV_EUI_LIST
from app.repository.cache import CACHE
from app.schemas.node_info import NodeInfo


# Business logic of the visualization routers.


class VisualizationService:
    # The function that draws the network graph of the system.
    def draw_network_graph(self) -> str:
        # Create a network graph.
        network_graph: Network = Network(height='600px', width='100%', directed=True, heading="")

        # Add nodes to the graph.
        network_graph.add_nodes([1, 2, 3, 4, 5],
                                x=[-300, -200, -100, 0, 100],
                                y=[200, -200, 200, -200, 200],
                                shape=["box", "box", "box", "box", "box"])
        
        # Add a bridge to the graph.
        network_graph.add_node(6, x=200, y=-200, label="Bridge", color="#DDA9FF", size=35)
        
        # Fix the position of nodes and a bridge.
        for node in network_graph.nodes:
            node.update({"physics": False})
        
        # Update information of nodes in the graph.
        for dev_address in range(0, 5):
            node: NodeInfo = CACHE.get_node_info(DEV_EUI_LIST[dev_address])

            # Add a device address, temperature, humidity, and LoRaWAN RSSI to a node label.
            node_info: str = f"Node{dev_address+1}\ntemperature: {node.temperature}\nhumidity: {node.humidity}\nRSSI: {node.rssiLoRaWAN}\n"
            network_graph.nodes[dev_address].update({"label": node_info})

            # Update a node information and add edges to the graph
            # according to LoRaWAN and LoRa Meshnet connection.
            if node.isLoRaWANConnect:
                network_graph.nodes[dev_address].update({"color": "#BCDAFF"})

            elif node.isLoRaMeshConnect:
                network_graph.nodes[dev_address].update({"color": "#B2FFB7"})
                
                if node.rssiLoRaMesh is not None:
                    network_graph.add_edge(dev_address+1, dev_address+2, arrows="to", color="#000000", label=f"RSSI: {node.rssiLoRaMesh}")
                    
            else:
                network_graph.nodes[dev_address].update({"color": "#FF8C96"})

        # Return html of the network graph.
        return network_graph.generate_html("network_graph.html")
    