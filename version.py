#!/usr/bin/python
# -*- coding: utf-8 -*-

# Copyright (c) 2023 Marius Gräfe
# Script to generate version.h from git output


import re
import sys
import subprocess
import os

productName = 'ts3sb'; # Set product name here

outFileVersion = 'src/version/version.h'
outFilePackage = 'deploy/package.ini'
pattern = 'v?([0-9]+)\\.([0-9]+)\\.([0-9]+)'


def git(*args):
	return subprocess.check_output(['git', *args], stderr=subprocess.DEVNULL).decode().strip()


def resolve_version():
	override = os.environ.get('RPSB_BUILD_VERSION', '').strip()
	if override:
		versionStr = override
	else:
		try:
			described = git('describe', '--tags', '--always', '--abbrev=7', '--dirty')
		except (subprocess.CalledProcessError, FileNotFoundError, OSError):
			described = ''

		# Tagged commits and commits after a tag keep the normal git-describe
		# format, e.g. v1.5.3 or v1.5.3-2-gd677d66.
		if re.search(pattern, described):
			return described

		# Untagged branches and pull requests have no comparable release
		# version. Keep the numeric version at zero and use the commit hash as
		# the development build identifier.
		try:
			shortHash = git('rev-parse', '--short=7', 'HEAD')
			dirty = git('status', '--porcelain', '--untracked-files=no') != ''
			return 'v0.0.0-dev.g' + shortHash + ('-dirty' if dirty else '')
		except (subprocess.CalledProcessError, FileNotFoundError, OSError):
			sha = os.environ.get('GITHUB_SHA', '').strip()
			if sha:
				return 'v0.0.0-dev.g' + sha[:7]
			raise RuntimeError('Unable to determine the build version. Set RPSB_BUILD_VERSION.')

	if not re.search(pattern, versionStr):
		raise RuntimeError('RPSB_BUILD_VERSION must contain a version such as v1.5.3.')
	return versionStr

def main():
	if len(sys.argv) > 1:
		if sys.argv[1:] == ['--print-version']:
			try:
				print(resolve_version())
				return 0
			except RuntimeError as exc:
				print('Error: ' + str(exc), file=sys.stderr)
				return 1
		print('Usage: version.py [--print-version]', file=sys.stderr)
		return 2

	try:
		versionStr = resolve_version()
	except RuntimeError as exc:
		print('Error: ' + str(exc), file=sys.stderr)
		return 1

	checkFile = 'release/git-state.txt'
	if os.path.isfile(checkFile):
		with open(checkFile, 'r') as fh:
			content = fh.read()
			if content == versionStr and os.path.isfile(outFileVersion) and os.path.isfile(outFilePackage):
				print('Output files exist and git tag did not change, not running version update')
				return 0

	print('Git change or missing file detected, re-creating files...')
	try:
		os.makedirs(os.path.dirname(checkFile), exist_ok=True)
		fh = open(checkFile, 'w')
		fh.write(versionStr)
	except:
		print('Unable to create git check file, write protected?')

	reObj = re.search(pattern, versionStr)
	if reObj == None:
		print('Pattern not found')
		return 1

	groups = list(reObj.groups())

	productNameCap = productName.upper()
	
	# Generate version.h
	sh = \
	'//CHANGES WILL BE OVERWRITTEN BY version.py\n\n' \
	'#ifndef ' + productName + '_all__version_H__\n' \
	'#define ' + productName + '_all__version_H__\n\n' \
	'#define ' + productNameCap + '_VERSION ' + ','.join(groups) + ',0\n' + \
	'#define ' + productNameCap + '_VERSION_S "' + versionStr + '"\n' + \
	'#define ' + productNameCap + '_VERSION_MAJOR ' + groups[0] + '\n' + \
	'#define ' + productNameCap + '_VERSION_MINOR ' + groups[1] + '\n' + \
	'#define ' + productNameCap + '_VERSION_REVISION ' + groups[2] + '\n' + \
	'#define ' + productNameCap + '_VERSION_BUILD ' + str(int(groups[0]) * 10000 + int(groups[1]) * 100 + int(groups[2])) + '\n' + \
	'\n#endif\n'
	
	os.makedirs(os.path.dirname(outFileVersion), exist_ok=True)
	with open(outFileVersion, 'w') as fh:
		fh.write(sh)
		fh.close()

	# Generate package.ini
	with open('src/package.ini.in', 'r') as fh:
		txt = fh.read().replace('@version@', versionStr)
	os.makedirs(os.path.dirname(outFilePackage), exist_ok=True)
	with open(outFilePackage, 'w') as fh:
		fh.write(txt)

	return 0


if __name__ == '__main__':
	sys.exit(main())
