from typing import Union

from pydantic import BaseModel


# Data format of Senet's uplink notification.
# It is based on Senet uplink API.
class UplinkRequest(BaseModel):
    devEui:     str
    gwEui:      Union[str, None] = None
    joinId:     Union[int, None] = None
    pdu:        Union[str, None] = None
    port:       Union[int, None] = None
    seqno:      Union[int, None] = None
    txtime:     Union[str, None] = None
    channel:    Union[int, None] = None
    datarate:   Union[int, None] = None
    freq:       Union[int, None] = None
    rssi:       Union[int, None] = None
    snr:        Union[int, None] = None
    ismBand:    Union[str, None] = None
    maxPayload: Union[int, None] = None
    appEui:     Union[str, None] = None
    ack:        Union[bool, None] = None
    ackDnMsgId: Union[int, None] = None
    devClass:   Union[str, None] = None
    devType:    Union[str, None] = None
    cfgLat:     Union[int, None] = None
    cfgLng:     Union[int, None] = None
    tags:       Union[str, None] = None
    metadata:   Union[str, None] = None
    devProfile: Union[str, None] = None
    fwVersion:  Union[str, None] = None
    gwRxTime:   Union[str, None] = None
