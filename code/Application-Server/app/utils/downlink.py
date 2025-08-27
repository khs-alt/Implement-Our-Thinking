from typing import Dict

import os
import httpx

from dotenv import load_dotenv

from app.schemas.downlink import DownlinkRequest


# The actual function that requests downlink to Senet.
def downlink_to_device(dev_eui: str, pdu: str) -> httpx.Response:
    load_dotenv()
    
    # Set the data of downlink request.
    # It is based on Senet downlink API.
    # Get downlink URL and developer API key from ".env" file.
    downlink_url: str = os.environ.get("DOWNLINK_URL")
    downlink_headers: Dict = {"authorization": os.environ.get("DEV_API_KEY")}
    downlink_params: Dict = DownlinkRequest(eui=dev_eui, pdu=pdu, confirmed=True, clear=True).dict()

    # Send a downlink request to Senet.
    downlink_response: httpx.Response = httpx.post(downlink_url, headers=downlink_headers, params=downlink_params)
    downlink_response.close()

    # Return a downlink response from Senet.
    return downlink_response
