#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)

# TODO: This must be set up in a config.ini file


# WARNING
# -------
# THE FOLLOWING CONSTANTS MUST NOT BE MODIFIED WITHOUT
# UPDATING THEM IN THE IMPLANT CODE. BEWARE OF THIS!!!

############ CODE DISPATCHING CONSTANTS ############
# General settings
IO_TRANSPORT_BUFFER_SIZE = 64 * 1024
PIPE_NAME                = '\\ufo'

# Verification IDs
VERIFICATION_ID_REQUEST  = 0x00544E54
VERIFICATION_ID_RESPONSE = 0x574f454d

# TODO: Rename ACTION with OPERATION
# Operation codes
READ_ACTION_CODE         = 0x523E5C3A
WRITE_ACTION_CODE        = 0x94D54BA3
EXECUTE_ACTION_CODE      = 0xE59F00D3
GETPROCADDR_ACTION_CODE  = 0x4F2ED534
############ CODE DISPATCHING CONSTANTS ############


############ IMPLANT ORCHESTRATION CONSTANTS ############
# Architecture IDs
X64_ARCH   = 0x0BF6
X86_ARCH   = 0x503A
#ARM64_ARCH = 0x9E32
############ IMPLANT ORCHESTRATION CONSTANTS ############

