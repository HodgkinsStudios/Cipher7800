#!/usr/bin/env python3
"""Exercise real SDL keyboard events, submenu navigation, restart persistence,
Ctrl+O, and data-folder command arguments; requires Xvfb, XTest and Python Xlib.
All state is isolated. The xdg-open stub records arguments, not a real desktop launch.
"""
import os, subprocess, tempfile, time
from pathlib import Path
from Xlib import X, XK, display
from Xlib.ext import xtest

with tempfile.TemporaryDirectory(prefix='c7800-release-') as td:
    p=Path(td); home=p/'home'; home.mkdir(); stub=p/'bin'; stub.mkdir()
    record=p/'opened.txt'; opener=stub/'xdg-open'
    opener.write_text('#!/bin/sh\nprintf "%s\\n" "$#" "$1" > "$C7800_OPEN_LOG"\n'); opener.chmod(0o755)
    env=dict(os.environ,HOME=str(home),XDG_CONFIG_HOME=str(p/'config'),XDG_DATA_HOME=str(p/'data'),CIPHER7800_NO_AUDIO='1',SDL_RENDER_DRIVER='software',PATH=str(stub)+':'+os.environ['PATH'],C7800_OPEN_LOG=str(record))
    root=p/'data/HodgkinsStudios/Cipher7800'; cfg=root/'config/desktop.ini'
    d=display.Display(); r=d.screen().root; proc=None
    def wait_window(prefix):
        for _ in range(100):
            for w in r.query_tree().children:
                try:
                    if w.get_attributes().map_state==X.IsViewable and (w.get_wm_name() or '').startswith(prefix): return w
                except Exception: pass
            if proc.poll() is not None: raise AssertionError('emulator exited unexpectedly')
            time.sleep(.1)
        raise AssertionError('window not found: '+prefix)
    def focus(w): w.set_input_focus(X.RevertToParent,X.CurrentTime); d.sync(); time.sleep(.15)
    def key(name,down):
        code=d.keysym_to_keycode(XK.string_to_keysym(name)); assert code,name
        xtest.fake_input(d,X.KeyPress if down else X.KeyRelease,code);d.sync()
    def tap(name): key(name,True);key(name,False);time.sleep(.12)
    def ctrl(name): key('Control_L',True);tap(name);key('Control_L',False);time.sleep(.2)
    def menu(col,row):
        ctrl('F1')
        for _ in range(col):tap('Right')
        for _ in range(row):tap('Down')
        tap('Return')
    def click(w,x,y):
        assert proc.poll() is None, f"emulator exited: {proc.returncode}";focus(w);pos=r.translate_coords(w,x,y);xtest.fake_input(d,X.MotionNotify,x=pos.x,y=pos.y);xtest.fake_input(d,X.ButtonPress,1);xtest.fake_input(d,X.ButtonRelease,1);d.sync();time.sleep(.18)
    def start():
        global proc
        proc=subprocess.Popen(['./bin/Cipher7800'],env=env);w=wait_window('Cipher7800 - 0.3');focus(w);return w
    def stop(): menu(0,4);assert proc.wait(timeout=6)==0
    try:
        w=start()
        # Keyboard-only select slot 3 using a submenu.
        menu(1,4);tap('Down');tap('Down');tap('Return')
        assert cfg.read_text().splitlines()[0].split()[-1]=='3'
        # Preferences via keyboard; click General and Audio settings.
        menu(3,0);click(w,420,257);click(w,420,292);click(w,90,204);click(w,420,257)
        assert 'appearance 2 0 90' in cfg.read_text(),cfg.read_text()
        # Visit every sidebar tab; exercise port 2 through actual UI clicks.
        for i in range(7):click(w,90,129+i*38)
        click(w,90,243);click(w,420,187) # Input > controller configuration
        click(w,210,117) # port 2 tab
        click(w,600,177);tap('q') # first P2 keyboard action
        # Save button is third in the four-button bottom row.
        click(w,680,674)
        assert 'bind 1 0 20 ' in cfg.read_text(),cfg.read_text()
        tap('Escape');menu(4,3)
        for _ in range(30):
            if record.exists():break
            time.sleep(.1)
        assert record.read_text().splitlines()==['1',str(root)]
        ctrl('o');dialog=wait_window('Load Atari 7800 ROM');focus(dialog);tap('Escape');time.sleep(.5);focus(w)
        stop();w=start();menu(3,0)
        # Toggle status on, keeping restored theme and volume. This writes loaded values back.
        click(w,420,292);assert 'appearance 2 1 90' in cfg.read_text(),cfg.read_text()
        assert cfg.read_text().splitlines()[0].split()[-1]=='3'
        assert 'bind 1 0 20 ' in cfg.read_text()
        tap('Escape');w.configure(width=900,height=650);d.sync();time.sleep(.3);menu(3,0);click(w,90,243);click(w,420,187);click(w,210,117);tap('Escape');stop()
        print('PASS: XTest keyboard menus/submenu slot 3, appearance/status/volume restart persistence, Ctrl+O chooser cancel, exact xdg-open path, all preference tabs, P2 binding and minimum-size navigation, keyboard Quit')
    finally:
        if proc is not None and proc.poll() is None:proc.terminate();proc.wait(timeout=5)
        d.close()
