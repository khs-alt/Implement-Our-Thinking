from typing import List

import os

from dotenv import load_dotenv


# Manage a full list of node device EUI registered in Senet.
# Using the list, the server can manage nodes.
# In other code files, this list is only read and should not be written.

# The actual device EUI value is managed as an environment variable in the ".env" file.
# If you want to add a new node device EUI,
# make new environment variable "NODE#" in the ".env" file and add it to the list.


# Find ".env" file and load environment variables.
load_dotenv()


# Make a list of node device EUI using environment variables.
# The index of the list is an address of node.
# This address is used to identify nodes LoRa mesh network mode.
DEV_EUI_LIST: List = [os.environ.get("NODE1"),
                      os.environ.get("NODE2"),
                      os.environ.get("NODE3"),
                      os.environ.get("NODE4"),
                      os.environ.get("NODE5")]
