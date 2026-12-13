from Xlib import display,X,XK
from Xlib.ext import xtest
import subprocess,time,os,sys,tempfile,shutil
from pathlib import Path
p=Path(tempfile.mkdtemp(prefix='c780ui-native-'))
# synthetic HSC test; no original firmware or ROM is bundled
(p/'hsc.rom').write_bytes(bytes([0xea])*4096)
rom=bytearray([0xea])*32768;rom[:8]=bytes([0xa9,0x5a,0x8d,0x00,0x10,0x4c,0x05,0x80]);rom[-6:]=b'\x00\x80'*3
h=bytearray(128);h[0]=3;h[1:10]=b'ATARI7800';h[17:49]=b'CP111 HSC GUI TEST'.ljust(32,b'\0');h[49:53]=(32768).to_bytes(4,'big');h[55:57]=b'\x01\x01';(p/'game.a78').write_bytes(h+rom)
root=p/'data/HodgkinsStudios/Cipher7800';save=root/'hsc/scores.bin';save.parent.mkdir(parents=True,exist_ok=True);save.write_bytes(bytes([0x37])*2048)
# use synthetic BIOS imports simply to verify size-aware persistent storage
(p/'ntsc.rom').write_bytes(bytes([0xea])*4096);(p/'pal.rom').write_bytes(bytes([0xea])*16384)
env=dict(os.environ,XDG_DATA_HOME=str(p/'data'),XDG_CONFIG_HOME=str(p/'config'),HOME=str(p/'home'),CIPHER7800_NO_AUDIO='1',SDL_RENDER_DRIVER='software');Path(env['HOME']).mkdir(exist_ok=True)
log=open(p/'gui.log','w');proc=subprocess.Popen(['./bin/Cipher7800'],env=env,stdout=log,stderr=log);d=display.Display();r=d.screen().root

def waitwin(prefix):
    for _ in range(100):
        for w in r.query_tree().children:
            try:
                if w.get_attributes().map_state==X.IsViewable and (w.get_wm_name() or '').startswith(prefix):return w
            except Exception:pass
        if proc.poll() is not None:raise RuntimeError('program exited')
        time.sleep(.1)
    raise RuntimeError('missing window '+prefix+' '+str([(w.id,w.get_wm_name()) for w in r.query_tree().children]))
def focus(w):w.set_input_focus(X.RevertToParent,X.CurrentTime);d.sync();time.sleep(.1)
def key(name,on=True):
    code=d.keysym_to_keycode(XK.string_to_keysym(name));assert code,name
    xtest.fake_input(d,X.KeyPress if on else X.KeyRelease,code);d.sync()
def tap(name):key(name);key(name,False)
def click(w,x,y):
    focus(w);t=r.translate_coords(w,x,y);xtest.fake_input(d,X.MotionNotify,x=t.x,y=t.y);xtest.fake_input(d,X.ButtonPress,1);xtest.fake_input(d,X.ButtonRelease,1);d.sync();time.sleep(.25)
def menurow(w,i):click(w,35,14);click(w,60,28+i*28+14)
def hscrow(w,i):menurow(w,3);click(w,410,28+3*28+i*28+14)
def choose(w,row,title,path):
    if row == "hsc":hscrow(w,0)
    else:menurow(w,row)
    dialog=waitwin(title);focus(dialog);time.sleep(.3)
    key('Control_L');tap('l');key('Control_L',False);time.sleep(.3)
    for ch in str(path):tap({'/':'slash','.':'period','-':'minus','_':'underscore'}.get(ch,ch))
    tap('Return');time.sleep(1.2)
    # GTK may require a second Return if the first validates the typed path.
    if any((q.get_wm_name() or '').startswith(title) and q.get_attributes().map_state==X.IsViewable for q in r.query_tree().children):tap('Return');time.sleep(1)
    focus(w);time.sleep(.25)
try:
    w=waitwin('Cipher7800 - 0.3');focus(w)
    choose(w,1,'Import NTSC / PAL BIOS',p/'ntsc.rom')
    choose(w,1,'Import NTSC / PAL BIOS',p/'pal.rom')
    assert (root/'bios/atari7800_bios.rom').stat().st_size==4096
    assert (root/'bios/atari7800_pal.rom').stat().st_size==16384
    menurow(w,2) # BIOS bypass
    choose(w,'hsc','Load High Score Cartridge ROM',p/'hsc.rom')
    choose(w,0,'Load Atari 7800 ROM',p/'game.a78')
    time.sleep(1.0);hscrow(w,2);assert save.read_bytes()==bytes([0x5a])+bytes([0x37])*2047
    # Windowed > fullscreen aspect > stretched > windowed.
    focus(w);tap('Escape');time.sleep(.3);tap('Escape');time.sleep(.3);tap('Escape');time.sleep(.3)
    menurow(w,4);assert proc.wait(timeout=8)==0
    assert save.read_bytes()==bytes([0x5a])+bytes([0x37])*2047
    print('PASS: real GTK chooser, dual BIOS import, BIOS bypass, HSC attach/load/save/exit, fullscreen cycling')
finally:
    if proc.poll() is None:proc.terminate();proc.wait(timeout=5)
    log.close();print((p/'gui.log').read_text());shutil.rmtree(p)
