# Which postmarketOS UIs pull in a package that needs the missing so:libxml2.so.2?
import re, sys, collections
import os
base = os.environ.get('IDX', os.path.expanduser('~/y21l-work/idx')) + '/'
pkgs = {}            # name -> (deps, provides)
prov = collections.defaultdict(list)
for repo in ['pmsd', 'pmos', 'main', 'community', 'testing']:   # priority order
    for blk in open(base + repo + '/APKINDEX').read().split('\n\n'):
        f = {}
        for line in blk.splitlines():
            if len(line) > 2 and line[1] == ':':
                f[line[0]] = line[2:]
        n = f.get('P')
        if not n or n in pkgs:
            continue
        deps = [d for d in f.get('D', '').split() if not d.startswith('!')]
        provides = [p.split('=')[0] for p in f.get('p', '').split()]
        pkgs[n] = (deps, provides)
        for p in provides:
            prov[p].append(n)
def clean(d):
    return re.split(r'[<>=~]', d)[0]
MISSING = 'so:libxml2.so.2'
broken = set() if prov.get(MISSING) else {n for n, (d, _) in pkgs.items() if any(clean(x) == MISSING for x in d)}
print('so:libxml2.so.2 providers:', prov.get(MISSING))
def closure(start):
    seen, path, todo = set(), {start: None}, [start]
    while todo:
        n = todo.pop()
        if n in seen or n not in pkgs:
            continue
        seen.add(n)
        for d in pkgs[n][0]:
            d = clean(d)
            cand = d if d in pkgs else (prov[d][0] if prov.get(d) else None)
            if cand and cand not in path:
                path[cand] = n
                todo.append(cand)
    return seen, path
for ui in sys.argv[1:]:
    name = 'postmarketos-ui-' + ui
    if name not in pkgs:
        print(f'{ui:16} not in repo'); continue
    seen, path = closure(name)
    hit = sorted(seen & broken)
    if not hit:
        print(f'{ui:16} OK  ({len(seen)} packages)')
    else:
        chain = [hit[0]]
        while path.get(chain[-1]):
            chain.append(path[chain[-1]])
        print(f'{ui:16} BROKEN via {", ".join(hit[:4])}  e.g. ' + ' <- '.join(chain))
