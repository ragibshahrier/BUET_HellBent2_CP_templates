# builds the team notebook PDF: python tools/build_notebook.py [out.pdf]
# needs Chrome or Edge (headless print) and internet for KaTeX (formulas in mathdoc/*.tex).
# order: 0 base.cpp, 1 Ragib, 2 Rayyan, 3 Tamim; folders and files in ASCII order. two passes: 2nd fills TOC page numbers
import os, re, sys, html, subprocess, json, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
PDF = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(REPO, 'notebook.pdf')
OUT = os.path.join(tempfile.gettempdir(), 'hb2_notebook.html')
CHROMES = [r'C:\Program Files\Google\Chrome\Application\chrome.exe', r'C:\Program Files (x86)\Google\Chrome\Application\chrome.exe',
           r'C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe', '/usr/bin/google-chrome', '/usr/bin/chromium',
           '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome']
CHROME = next((c for c in CHROMES if os.path.exists(c)), None)
if not CHROME: sys.exit('Chrome / Edge not found: add its path to CHROMES')
SKIP = re.compile(r'\.(pdf|exe|bat|prob)$', re.I)
PARTS = [('Ragib_Template', 'Ragib'), ('Rayyan_Template', 'Rayyan'), ('Tamim_Template', 'Tamim')]

def files_of(part):
    res = []
    for root, ds, fs in os.walk(os.path.join(REPO, part)):
        ds[:] = [d for d in ds if not d.startswith('.')]
        for f in fs:
            if f.startswith('.') or SKIP.search(f): continue
            rel = os.path.relpath(os.path.join(root, f), os.path.join(REPO, part)).replace('\\', '/')
            res.append(rel)
    out = []
    for rel in res:
        p = rel.split('/')
        if p[0] == 'templates': p = p[1:]
        sub, title = (p[0], '/'.join(p[1:])) if len(p) > 1 else ('misc', p[0])
        out.append((sub, title, rel))
    return sorted(out, key=lambda x: (x[0], x[1]))  # ASCII order

KW = set('if else for while do return break continue switch case default goto struct class union enum template typename '
         'using namespace public private protected const constexpr static inline virtual operator new delete this friend '
         'true false nullptr sizeof typedef auto mutable explicit try catch throw noexcept'.split())
TY = set('int long short char bool double float void unsigned signed ll ld ull vi vvi pi vpi vll pll si mii string vector '
         'array pair map set multiset unordered_map unordered_set deque queue stack priority_queue bitset complex size_t '
         'int32_t int64_t uint32_t uint64_t __int128 i128 Point Point3 Node T'.split())
TOK = re.compile(r'''(?P<c>//.*)|(?P<s>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*')|(?P<p>^\s*#\s*\w+)|(?P<n>\b\d[\d.]*(?:e[+-]?\d+)?[a-zA-Z]*\b)|(?P<w>\b[A-Za-z_]\w*\b)''')
TYPEKW = {'unsigned', 'signed', 'const', 'static', 'inline', 'constexpr', 'auto', 'friend', 'virtual', 'explicit'}
NOTDEF = KW | {'return', 'else', 'new', 'delete', 'case', 'throw', 'sizeof', 'do', 'operator'}
def is_def(line, m, code_end):  # identifier m (followed by '(') starts a function definition?
    name = m.group(0)
    if name in NOTDEF: return False
    k = m.end()
    while k < code_end and line[k] == ' ': k += 1
    if k >= code_end or line[k] != '(': return False
    before = line[:m.start()].rstrip()
    if before.endswith(('&&', '||', '**')): return False
    b2 = before.rstrip('*& ')
    if not b2 or not (b2[-1] == '>' or re.search(r'[A-Za-z_]\w*$', b2)): return False
    pw = re.search(r'([A-Za-z_]\w*)$', b2)
    if pw and pw.group(1) in NOTDEF - TYPEKW: return False
    if b2 != before and not (pw and (pw.group(1) in TY or pw.group(1)[0].isupper()) or b2[-1] == '>'): return False  # 'x * f(' is a product
    depth, j = 0, k
    while j < code_end:
        depth += line[j] == '('; depth -= line[j] == ')'
        if depth == 0: break
        j += 1
    rest = line[j + 1:code_end].strip() if j < code_end else ''
    return rest == '' or rest.startswith(('{', 'const', '->', ':', 'noexcept'))

def hl_line(line):
    ms = list(TOK.finditer(line))
    code_end = next((m.start() for m in ms if m.lastgroup == 'c'), len(line))
    out, last = [], 0
    for m in ms:
        out.append(html.escape(line[last:m.start()])); t = html.escape(m.group(0)); k = m.lastgroup
        if k == 'w': cls = 'f' if is_def(line, m, code_end) else 'k' if m.group(0) in KW else 'y' if m.group(0) in TY else None
        else: cls = k
        out.append(f'<span class={cls}>{t}</span>' if cls else t); last = m.end()
    out.append(html.escape(line[last:]))
    return ''.join(out)

def code_html(src):
    lines = src.expandtabs(4).split('\n')
    while lines and not lines[-1].strip(): lines.pop()
    while lines and not lines[0].strip(): lines.pop(0)
    res, blank = [], False
    for l in lines:
        if not l.strip():
            if blank: continue
            blank = True
        else: blank = False
        res.append(hl_line(l))
    return '<pre>' + '\n'.join(res) + '</pre>'

def note_html(src):  # each line "statement: idea" -> statement in bold blue
    out = []
    for l in src.strip().split('\n'):
        if not l.strip(): continue
        m = re.match(r'^([^:]{3,160}?):\s(.*)$', l)
        body = f'<b>{html.escape(m.group(1))}:</b> {html.escape(m.group(2))}' if m else html.escape(l)
        out.append('<div class=nl>&#9656; ' + body + '</div>')
    return '<div class=note>' + ''.join(out) + '</div>'

def tex_html(src):
    s = src
    s = re.sub(r'^\{\\scriptsize[^\n]*\n', '', s)
    s = re.sub(r'\\providecommand[^\n]*\n', '', s)
    s = s.rstrip().rstrip('}')
    # protect math
    maths = []
    def keep(m): maths.append(m.group(0)); return f'\x00{len(maths)-1}\x00'
    s = re.sub(r'\$\$.*?\$\$|\$.*?\$', keep, s, flags=re.S)
    s = html.escape(s, quote=False)
    s = re.sub(r'\\Hd\{([^}]*)\}', r'<b class=hd>\1</b>', s)
    s = re.sub(r'\\textbf\{([^}]*)\}', r'<b>\1</b>', s)
    s = re.sub(r'\\emph\{([^}]*)\}|\\textit\{([^}]*)\}', lambda m: '<i>%s</i>' % (m.group(1) or m.group(2)), s)
    s = s.replace('\\#', '#').replace('\\%', '%').replace('\\&', '&amp;').replace('\\_', '_').replace('~', ' ')
    s = re.sub(r'\\(par|smallskip|medskip|bigskip|noindent)\b', '', s)
    s = re.sub(r'\n\s*\n', '<br>', s).replace('\n', '<br>')
    s = re.sub(r'\x00(\d+)\x00', lambda m: html.escape(maths[int(m.group(1))], quote=False), s)
    return '<div class=tex>' + s + '</div>'


def build(PAGES):
    body, toc = [], []
    def sec(level, num, title):
        anchor = 's' + num.replace('.', '_')
        pg = PAGES.get(num, '')
        if level < 3: toc.append(f'<div class="t{level}"><span>{num} {html.escape(title)}</span><span>{pg}</span></div>')
        tag = {1: 'h1', 2: 'h2', 3: 'h3'}[level]
        body.append(f'<{tag} id={anchor} data-num="{num}">{num} {html.escape(title)}</{tag}>')

    sec(1, '0', 'Base template')
    body.append(code_html(open(os.path.join(REPO, 'base.cpp'), encoding='utf-8', errors='replace').read()))
    for pi, (part, name) in enumerate(PARTS, 1):
        sec(1, str(pi), name)
        subs = []
        for sub, title, rel in files_of(part):
            if sub not in subs: subs.append(sub)
        si_map = {s: i for i, s in enumerate(subs, 1)}
        cnt = {}
        cur = None
        for sub, title, rel in files_of(part):
            si = si_map[sub]
            if sub != cur: sec(2, f'{pi}.{si}', sub); cur = sub
            cnt[sub] = cnt.get(sub, 0) + 1
            sec(3, f'{pi}.{si}.{cnt[sub]}', title)
            src = open(os.path.join(REPO, part, rel), encoding='utf-8', errors='replace').read()
            if rel.endswith('.tex'): body.append(tex_html(src))
            elif rel.endswith('.txt'): body.append(note_html(src))
            else: body.append(code_html(src))

    doc = f'''<!DOCTYPE html><html><head><meta charset=utf-8>
    <link rel=stylesheet href="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/katex.min.css">
    <script src="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/katex.min.js"></script>
    <script src="https://cdn.jsdelivr.net/npm/katex@0.16.11/dist/contrib/auto-render.min.js"></script>
    <style>
    @page {{ size: A4 landscape; margin: 7mm 6mm 7mm 6mm; }}
    body {{ margin: 0; font-family: Consolas, "DejaVu Sans Mono", monospace; font-size: 6.4pt; line-height: 1.17; column-count: 3; column-gap: 4mm; column-rule: 0.5pt solid #e8d9b8; }}
    pre {{ margin: 0 0 2px 0; white-space: pre-wrap; word-break: break-all; font-family: inherit; }}
    body {{ color: #222; }}
    .c {{ color: #3f8f5a; font-style: italic; }} .s {{ color: #c2620a; }} .k {{ font-weight: bold; color: #8e3a9d; }}
    .f {{ color: #d32f2f; font-weight: bold; }} .p {{ color: #a0527a; }} .y {{ color: #00897b; }} .n {{ color: #b8860b; }}
    h1 {{ font-size: 9pt; margin: 3px 0 2px; padding: 1px 5px; background: #24584b; color: #fff8e7; letter-spacing: 0.3px; break-after: avoid; }}
    h2 {{ font-size: 7.8pt; margin: 3px 0 1px; color: #24584b; border-bottom: 1pt solid #e3a33b; break-after: avoid; }}
    h3 {{ font-size: 6.9pt; margin: 2px 0 1px; background: #fdf0d8; color: #3a2c14; padding: 0 3px; border-left: 2.5pt solid #e3a33b; break-after: avoid; }}
    .tex, .note {{ font-family: Arial, sans-serif; font-size: 6.4pt; line-height: 1.22; margin-bottom: 2px; }}
    .note b {{ color: #b8432c; }} .nl {{ margin-bottom: 1px; }}
    .tex .hd {{ display: block; margin-top: 2px; color: #24584b; }}
    .katex {{ font-size: 1.0em; }}
    .title {{ font-family: Arial, sans-serif; color: #24584b; font-size: 13pt; font-weight: bold; text-align: center; margin: 0 0 3px; }}
    .toc {{ font-family: Arial, sans-serif; font-size: 6.6pt; margin-bottom: 4px; }}
    .toc div {{ display: flex; justify-content: space-between; }}
    .t1 {{ font-weight: bold; margin-top: 2px; color: #24584b; }} .t2 {{ padding-left: 8px; }}
    </style></head><body>
    <div class=title>BUET HellBent 2.0</div>
    <div class=toc>{''.join(toc)}</div>
    {''.join(body)}
    <script>renderMathInElement(document.body, {{delimiters: [{{left: "$$", right: "$$", display: false}}, {{left: "$", right: "$", display: false}}], throwOnError: false}});</script>
    </body></html>'''
    open(OUT, 'w', encoding='utf-8').write(doc)
    subprocess.run([CHROME, '--headless=new', '--disable-gpu', '--no-pdf-header-footer', '--virtual-time-budget=15000',
                    '--print-to-pdf=' + PDF, 'file:///' + OUT.replace('\\', '/')], check=True, capture_output=True)

def heading_pages():
    import pymupdf  # pip install pymupdf
    pg = {}
    for i, p in enumerate(pymupdf.open(PDF)):
        for b in p.get_text('dict')['blocks']:
            for l in b.get('lines', []):
                for sp in l['spans']:
                    m = re.match(r'^(\d+(?:\.\d+)*) ', sp['text'])
                    if sp['size'] > 6.8 and m and m.group(1) not in pg: pg[m.group(1)] = i + 1
    return pg

build({})
try:
    build(heading_pages())
except ImportError:
    print('pymupdf not installed: TOC has no page numbers')
print('wrote', PDF)
