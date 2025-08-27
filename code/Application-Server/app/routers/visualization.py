from fastapi import APIRouter, Request
from fastapi.responses import HTMLResponse
from fastapi.templating import Jinja2Templates

from app.services.visualization import VisualizationService


# Routers which processes a HTTP request related to the bridge.


# Set the basic information of the routers.
# There is no prefix because a visualization page is a main page of web application.
router = APIRouter(
    tags=["visualization"],
    responses={404: {"description": "Not found"}},
)

# Use a template engine "Jinja2".
templates = Jinja2Templates(directory="app/templates")


# Show the network graph of the system (Return HTML).
# Main page of the web appliacation.
# Method: GET
# URI: [Domain Name]/
# Required data: None.
@router.get("/", response_class=HTMLResponse)
async def show_network_graph(request: Request):
    network_graph_html: str = VisualizationService().draw_network_graph()
    return templates.TemplateResponse("network_graph.html", {"request": request, "network_graph_html": network_graph_html})
