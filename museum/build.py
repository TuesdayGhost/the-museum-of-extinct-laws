"""Subsets the fonts to the characters the museum uses (needs FONT_DIR with the original TTFs; skipped if unset) and
bundles everything into museum/museum.html, a single file that works offline."""
import os,re,base64,subprocess,glob
H=os.path.dirname(os.path.abspath(__file__));os.chdir(H)
src=''.join(open(f,encoding='utf8').read() for f in('index.html','rooms.js','office.js','main.js'))
F={'KaiseiTokumin_800ExtraBold':('Kaisei Tokumin',800),'ZenKakuGothicNew_400Regular':('Zen Kaku Gothic New',400),'ZenKakuGothicNew_700Bold':('Zen Kaku Gothic New',700)}
if os.environ.get('FONT_DIR'):
    chars=''.join(sorted(set(src)|{chr(c) for c in range(32,127)}|set('†◎○×→–—’“”²³…·():?')))
    open('/tmp/museum_chars.txt','w',encoding='utf8').write(chars)
    for f in F: subprocess.run(['pyftsubset',f"{os.environ['FONT_DIR']}/{f}.ttf",'--text-file=/tmp/museum_chars.txt','--flavor=woff2','--layout-features=*',f'--output-file=fonts/{f}.woff2'],check=True)
    os.remove('/tmp/museum_chars.txt')
css=lambda u:''.join(f'@font-face{{font-family:"{n}";font-weight:{w};font-display:swap;src:url({u(f)}) format("woff2")}}\n' for f,(n,w) in F.items())
open('fonts.css','w').write(css(lambda f:f'fonts/{f}.woff2'))
inl=css(lambda f:'data:font/woff2;base64,'+base64.b64encode(open(f'fonts/{f}.woff2','rb').read()).decode())
h=open('index.html',encoding='utf8').read()
h=h.replace('<link rel="stylesheet" href="fonts.css">','<style>'+inl+'</style>').replace('<link rel="stylesheet" href="style.css">','<style>'+open('style.css',encoding='utf8').read()+'</style>')
h=re.sub(r'<script src="([^"]+)"></script>',lambda m:'<script>'+open(m.group(1),encoding='utf8').read().replace('</script','<\\/script')+'</script>',h)
open('museum.html','w',encoding='utf8').write(h);print('museum.html',len(h)//1024,'KB')
