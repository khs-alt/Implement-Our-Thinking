from fastapi import FastAPI

from app.routers import node
from app.routers import bridge
from app.routers import visualization

from app.repository.cache import CACHE
from app.repository.connection_set import CONNECTION_SET
from app.services.bridge import BridgeService
from app.services.node import NodeService


# The main file of the application server using FastAPI.


# Make an object of FastAPI.
app = FastAPI()


# Include routers.
app.include_router(node.router)
app.include_router(bridge.router)
app.include_router(visualization.router)


# Clear the application server. (Initialization)
# Method: GET
# URI: [Domain Name]/clear
# Required data: None.
@app.get("/clear")
def read_root():
    CACHE.clear()
    CONNECTION_SET.clear()
    BridgeService.is_timer_start = False
    NodeService.is_after_timeout = False
    return {"status": "clear"}
