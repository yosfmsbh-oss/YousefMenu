#!/usr/bin/env python3
"""YousefMenu V1: Add an opt-in Arabic catalog without editing binaries."""
import argparse
import json
from pathlib import Path
import subprocess
import sys
import re

def apply(root, labels, dry=False):
    locale_dir = root / 'data/locales'
    en = json.loads((locale_dir / 'en.json').read_text(encoding='utf-8'))
    if en.get('schema') != 1 or en.get('code') != 'en' or en.get('id') != 0:
        raise ValueError('Unexpected English catalog schema')
    source = en['strings']
    unknown = labels.keys() - source.keys()
    if unknown:
        raise ValueError('Unknown keys: ' + ', '.join(sorted(unknown)))
    token = re.compile(r'%(?:[-+ #0]*\d*(?:\.\d+)?(?:hh|h|ll|l|j|z|t|L)?[diuoxXfFeEgGaAcspn%])|~[^~]+~')
    for key, value in labels.items():
        if not isinstance(value, str) or not value or '\0' in value or len(value.encode('utf-8')) >= 128:
            raise ValueError('Invalid translation: ' + key)
        if token.findall(source[key]) != token.findall(value):
            raise ValueError('Format placeholders differ: ' + key)
    catalogs = [json.loads(p.read_text(encoding='utf-8')) for p in locale_dir.glob('*.json') if p.name != 'ar.json']
    existing = locale_dir / 'ar.json'
    if existing.exists():
        raise ValueError('ar.json already exists')
    locale_id = max(c['id'] for c in catalogs) + 1
    catalog = {'schema': 1, 'id': locale_id, 'code': 'ar', 'name': 'Arabic', 'strings': source | labels}
    print(f'{len(labels)} Arabic labels / {len(source)} total; other labels remain English; id={locale_id}')
    if dry:
        return
    generator = root / 'tools/generate_locales.py'
    if not generator.is_file():
        raise ValueError('Missing upstream locale generator')
    existing.write_text(json.dumps(catalog, ensure_ascii=False, indent=2)+'\n', encoding='utf-8')
    try:
        subprocess.run([sys.executable, str(generator)], cwd=root, check=True)
    except BaseException:
        existing.unlink(missing_ok=True)
        raise
    print('Arabic catalog added.')

if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('source', type=Path)
    p.add_argument('--dry-run', action='store_true')
    args = p.parse_args()
    labels = json.loads(Path(__file__).with_name('ar_labels.json').read_text(encoding='utf-8'))
    apply(args.source.resolve(), labels, args.dry_run)
