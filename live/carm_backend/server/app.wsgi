#! /usr/bin/python3.8
# -*- coding: utf-8 -*-

import sys
print(sys.executable)

import logging
logging.basicConfig(stream=sys.stderr)

sys.path.insert(0, '/var/www/backend/carm_backend/server')

print(sys.path)

#* from teach.server import app as application
from app import app as application

application.secret_key = 'fhkjdskjgf(anything)'

if __name__ == '__main__':
    print('everything is fine')
