#!/usr/bin/env python3
"""Zet de controlegetallen van de ingebouwde scripts in de Content-Security-Policy van excel-viewer.html.

Draai dit na elke wijziging aan een script in dat bestand; anders weigert de browser het script.
Met --controle wordt niets geschreven en is de afsluitcode 1 als het bestand niet klopt.
"""
import base64
import hashlib
import pathlib
import re
import sys

BESTAND = pathlib.Path(__file__).with_name('excel-viewer.html')
html = BESTAND.read_text(encoding='utf-8')
hashes = [
    "'sha256-" + base64.b64encode(hashlib.sha256(tekst.encode('utf-8')).digest()).decode() + "'"
    for tekst in re.findall(r'<script>(.*?)</script>', html, re.S)
]
nieuw, aantal = re.subn(r'script-src [^;"]*', lambda _: 'script-src ' + ' '.join(hashes), html, count=1)
if aantal != 1 or len(hashes) != 3:
    sys.exit(f'Onverwacht bestand: {len(hashes)} scripts en {aantal} script-src gevonden.')
if '--controle' in sys.argv:
    sys.exit(0 if nieuw == html else 'De controlegetallen kloppen niet; draai csp-bijwerken.py.')
BESTAND.write_text(nieuw, encoding='utf-8', newline='\n')
print('Bijgewerkt.' if nieuw != html else 'Klopte al.')
