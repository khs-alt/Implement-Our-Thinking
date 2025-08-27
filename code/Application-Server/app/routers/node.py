from fastapi import APIRouter

from app.schemas.uplink import UplinkRequest
from app.services.node import NodeService


# Routers which processes a HTTP request related to the node.


# Set the basic information of the routers.
router = APIRouter(
    prefix="/nodes",
    tags=["node"],
    responses={404: {"description": "Not found"}},
)


# Show the uplink data of connected nodes.
# Method: GET
# URI: [Domain Name]/nodes/appDataStream
# Required data: None.
@router.get("/appDataStream")
async def show_node_uplink_data():
    return NodeService().show_node_uplink_data()


# Get the uplink notification of a node from Senet.
# Method: POST
# URI: [Domain Name]/nodes/appDataStream
# Required data: Json data of type UplinkRequest in the body.
@router.post("/appDataStream")
async def uplink_from_node(uplink: UplinkRequest):
    return NodeService().uplink_from_node(uplink)


# Downlink to a node for debugging.
# If the node receive "33", the downlink is succeeded.
# Method: GET
# URI: [Domain Name]/nodes/downlink
# Required data: None.
@router.get("/downlink")
async def downlink_to_node():
    return NodeService().downlink_to_connected_nodes("33")
