from typing import Union

from pydantic import BaseModel


# Data format for requesting downlink to Senet.
# It is based on Senet downlink API.
class DownlinkRequest(BaseModel):
    eui:            str
    pdu:            str
    port:           Union[int, None] = None
    confirmed:      Union[bool, None] = None
    timeoutMinutes: Union[int, None] = None
    clear:          Union[bool, None] = None
    immediate:      Union[bool, None] = None


# Data format of downlink response from Senet.
# It is based on Senet downlink API.
class DownlinkResponse(BaseModel):
    message:    str
    msgId:      int
