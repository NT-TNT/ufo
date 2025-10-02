#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import utils

def init(code_dispatcher):
	code_dispatcher.write_memory(0, b'\0')