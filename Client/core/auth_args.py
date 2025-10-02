#!/usr/bin/env python3
# Author: Diego Garcia Iglesias (dgarcia - TNT)
# Client argument parser
from __future__ import division
from __future__ import print_function
import argparse
import logging
import sys
from impacket import version
#from impacket.examples import logger
from core import logger
from impacket.examples.utils import parse_target
from impacket.krb5.keytab import Keytab







class AuthFileSyntaxError(Exception):
	'''raised by load_smbclient_auth_file if it encounters a syntax error
	while loading the smbclient-style authentication file.'''
	def __init__(self, path, lineno, reason):
		self.path=path
		self.lineno=lineno
		self.reason=reason

	def __str__(self):
		return 'Syntax error in auth file %s line %d: %s' % (
			self.path, self.lineno, self.reason )



def load_smbclient_auth_file(path):
	'''Load credentials from an smbclient-style authentication file (used by
	smbclient, mount.cifs and others).  returns (domain, username, password)
	or raises AuthFileSyntaxError or any I/O exceptions.'''
	lineno=0
	domain=None
	username=None
	password=None
	for line in open(path):
		lineno+=1

		line = line.strip()

		if line.startswith('#') or line=='':
			continue

		parts = line.split('=',1)
		if len(parts) != 2:
			raise AuthFileSyntaxError(path, lineno, 'No "=" present in line')

		(k,v) = (parts[0].strip(), parts[1].strip())

		if k=='username':
			username=v
		elif k=='password':
			password=v
		elif k=='domain':
			domain=v
		else:
			raise AuthFileSyntaxError(path, lineno, 'Unknown option %s' % repr(k))

	return (domain, username, password)






class AuthArgparser:
	def __init__(self):
		# Authentication data - User:Pass authentication
		self.username = None
		self.password = None
		self.domain   = None
	
		# Authentication data - Pass the Hash authentication
		self.lm_hash = None
		self.nt_hash = None
	
		# Authentication data - Pass the ticket authentication
		self.do_kerberos = None
		self.aes_key     = None

		# Authentication data - NT AUTHORITY\ANONYMOUS authentication
		self.anonymous = None
	
		# Conectivity data
		self.dc_host   = None
		self.port      = None
		self.target    = None  # Here should be a DNS/NETBIOS/LLMNR hostname
		self.target_ip = None  # Here should be an IP, and this will be used instead of self.target when establishing the connection if its value is not "None"
		self.timeout   = None


		# Description and help (adds automatically parameter -h)
		arguments = argparse.ArgumentParser(add_help = True, description = 'Toolkit aimed to interact with Windows remotely.')

		# Positional arguments (MANDATORY)
		arguments.add_argument('target', action='store', help='[[domain/]username[:password]@]<targetName or address>')
		arguments.add_argument('-debug', action='store_true', help='Turn DEBUG output ON')
		arguments.add_argument('-ts', action='store_true', help='Adds timestamp to every logging output')

		# Authentication arguments
		authentication = arguments.add_argument_group('authentication')
		authentication.add_argument('-hashes', action="store", metavar="[LMHASH]:NTHASH", help='NT/LM hashes (LM hash can be empty)')
		authentication.add_argument('-no-pass', action="store_true", help='don\'t ask for password (useful for -k)')
		authentication.add_argument('-k', action="store_true", help='Use Kerberos authentication. Grabs credentials from ccache file '
		                '(KRB5CCNAME) based on target parameters. If valid credentials '
		                'cannot be found, it will use the ones specified in the command line')
		authentication.add_argument('-aesKey', action="store", metavar="hex key", help='AES key to use for Kerberos Authentication (128 or 256 bits)')
		authentication.add_argument('-anonymous', action="store_true", help='Uses anonymous authentication via NT AUTHORITY\\ANONYMOUS LOGON. This should not work with most of the RPC interfaces')
		authentication.add_argument('-A', action="store", metavar="authfile", help="smbclient/mount.cifs-style authentication file. See smbclient man page's -A option.")
		authentication.add_argument('-keytab', action="store", help='Read keys for SPN from keytab file (Alternative Kerberos authentication for linux TGTs/TGSs)')

		# Connection arguments
		connection = arguments.add_argument_group('connection')
		connection.add_argument('-port', action="store", metavar="port", help='SMB port of the target. If omitted, it will use the default port 445.')
		connection.add_argument('-dc-ip', action="store", metavar="ip address", help='IP Address of the domain controller. If omitted it will use the domain part (FQDN) specified in the target parameter')
		connection.add_argument('-target-ip', action='store', metavar="ip address", help='IP Address of the target machine. If omitted it will use whatever was specified as target. '
		                'This is useful when target is the NetBIOS name or Kerberos name and you cannot resolve it')
		connection.add_argument('-timeout', action='store', default='10', help='Socket timeout out when connecting to the target (default 10 sec)')


		# If no arguments specified, print the help message
		if len(sys.argv) == 1:
			arguments.print_help()
			sys.exit(1)

		# Parse the arguments inside the options variable
		options = arguments.parse_args()
	

		### LOGGER FORMATTING ###
		# Changes the logging verbosity if -debug parameter has been specified
		# Include timestamps if specified
		logger.init(options.ts)
		if options.debug is True:
			# Sets visible the debug logging
			logging.getLogger().setLevel(logging.DEBUG)
			
			# Prints the Impacket banner (version)
			logging.debug(version.BANNER[:-1])

			# Prints the Library's installation path
			logging.debug(version.getInstallationPath())
		else:
			# Doesn't set visible the debug logging
			logging.getLogger().setLevel(logging.INFO)


		### BASIC AUTH INFO ###

		# Parse domain/username:password@target. "domain" and "password" can be omited if "username" is specified. "username" can be omitted
		self.domain, self.username, self.password, self.target = parse_target(options.target)

		# Fix domain data
		if self.domain is None:
			self.domain = ''

		# Assign SMB port
		if options.port:
			self.port = options.port
		else:
			self.port = 445


		# Assign Target IP and DC host if necessary
		if options.target_ip:
			self.target_ip = options.target_ip
		else:
			self.target_ip = self.target

		self.dc_host = options.dc_ip

		self.timeout = options.timeout

		# Check if NT hash and LM hash have been provided. This is for "Pass the Hash" authentication
		if options.hashes is not None:
			self.lm_hash, self.nt_hash = options.hashes.split(':')
		else:
			self.lm_hash = ''
			self.nt_hash = ''
		
		# Use the smbclient auth file if provided
		if options.A is not None:
			(domain, username, password) = load_smbclient_auth_file(options.A)
			logging.debug('loaded smbclient auth file: domain=%s, username=%s, password=%s' % (repr(domain), repr(username), repr(password)))



		### KERBEROS ###

		# Use the Keytab if provided (kerberos authentication file)
		if options.keytab is not None:
			Keytab.loadKeysFromKeytab(options.keytab, username, domain, options)
			options.k = True
		
		# If AES Key has been provided, use "Pass the Ticket" authentication (Kerberos)
		if options.aesKey is not None: 
			options.k = True
		self.do_kerberos = options.k
		self.aes_key = options.aesKey

		# Anonymous authentication		
		self.anonymous = options.anonymous



		### SANITY CHECKS ###

		# If:
		# - A username has been provided
		# - A password has not been provided
		# - The -no-pass argument has not been provided
		# - LM:NT hashes have not been provided (Pass the Hash)
		# - AES Key has not been provided (Kerberos authentication - Pass the Ticket) # TODO: This check may be deleted
		# - The -k option has not been provided (Kerberos authentication - Pass the Ticket)
		# Ask for a password
		if self.username != '' and self.password == '' and options.no_pass is False and options.hashes is None and options.aesKey is None and options.k is False:
			from getpass import getpass
			self.password = getpass("Password:")
		
		# If anonymous mode is used and any other authentication is used at the same time, exit with an error
		if self.anonymous == True and (self.do_kerberos == True or self.username != ''):
			logging.critical("Anonymous mode cannot be used if an authentication method is already being used. Aborting")
			sys.exit(1)
