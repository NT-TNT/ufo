#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
from core import constants
from impacket.smbconnection import SMBConnection




class ImplantPipe():
	def __init__(self, auth_args):
		self.__smb_client = SMBConnection(auth_args.target, auth_args.target_ip, sess_port=auth_args.port)

		self.__smb_client.negotiateSession()
		
		if auth_args.do_kerberos:
			self.__smb_client.kerberosLogin(
				auth_args.username,
				auth_args.password,
				domain   = auth_args.domain,
				lmhash   = auth_args.lm_hash,
				nthash   = auth_args.nt_hash,
				aesKey   = auth_args.aes_key,
				kdcHost  = auth_args.dc_host,
				TGT      = None,
				useCache = True)
		else:
			self.__smb_client.login(
				auth_args.username,
				auth_args.password,
				domain = auth_args.domain,
				lmhash = auth_args.lm_hash,
				nthash = auth_args.nt_hash)

		# This code opens the connection
		self.__tree_id = self.__smb_client.connectTree('\\IPC$')

		self.__smb_client.waitNamedPipe(self.__tree_id, constants.PIPE_NAME)

		self.__file_id = self.__smb_client.openFile(self.__tree_id, constants.PIPE_NAME)

		self.__smb_client.setTimeout(1000000)



	def close(self):
		# This code is used to close the connection
		self.__smb_client.closeFile(self.__tree_id, self.__file_id)
		self.__smb_client.logoff()
		self.__smb_client.close()


	def read(self) -> bytes:
		return self.__smb_client.readNamedPipe(self.__tree_id, self.__file_id, bytesToRead = constants.IO_TRANSPORT_BUFFER_SIZE)


	def write(self, data: bytes):
		self.__smb_client.writeNamedPipe(self.__tree_id, self.__file_id, data, waitAnswer = True)