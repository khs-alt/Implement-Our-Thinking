from fastapi import APIRouter

from app.config.dev_eui_list import DEV_EUI_LIST
from app.repository.connection_set import CONNECTION_SET
from app.schemas.uplink import UplinkRequest
from app.services.bridge import BridgeService


# Routers which processes a HTTP request related to the bridge.


# Set the basic information of the routers.
router = APIRouter(
    prefix="/bridge",
    tags=["bridge"],
    responses={404: {"description": "Not found"}},
)


# Show the list of unconnected nodes.
# Method: GET
# URI: [Domain Name]/bridge/unconnectedNodes
# Required data: none.
@router.get("/unconnectedNodes")
async def show_unconnected_nodes():
    return {"unconnected": set(DEV_EUI_LIST)-CONNECTION_SET}


# Get the uplink notification of bridge from Senet.
# Method: POST
# URI: [Domain Name]/bridge/appDataStream
# Required data: json data of type UplinkRequest in the body.
@router.post("/appDataStream")
async def uplink_from_bridge(uplink: UplinkRequest):
    return await BridgeService().uplink_from_bridge(uplink)


# Show a boolean value about whether the server's timer has started or not for debugging.
# If the server's timer has started, it means that the server got the first uplink from the bridge.
# Method: GET
# URI: [Domain Name]/bridge/timer
# Required data: none.
@router.get("/timer")
async def show_is_timer_start():
    return BridgeService.is_timer_start
