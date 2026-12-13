#!/usr/bin/env python3
"""Compare two local builds, using a synthetic ROM and isolated runtime state.
Run under Xvfb with no concurrent builds for representative timing results.
"""
import ctypes as C, hashlib, os, statistics, subprocess, sys, tempfile, time
from pathlib import Path

old,new=map(lambda x:Path(x).resolve(),sys.argv[1:3])
with tempfile.TemporaryDirectory(prefix='c7800-compare-') as td:
    p=Path(td); rom=bytearray([0xea])*32768
    # background and TIA audio register setup, RAM and input loop
    code=bytes([0xa9,0x46,0x85,0x20,0xa9,0x04,0x85,0x15,0xa9,0x08,0x85,0x17,0xa9,0x0f,0x85,0x19,0xee,0x00,0x18,0xad,0x80,0x02,0x8d,0x01,0x18,0x4c,0x10,0x80]);rom[:len(code)]=code;rom[-6:]=b'\x00\x80'*3
    h=bytearray(128);h[0]=3;h[1:10]=b'ATARI7800';h[17:49]=b'RELEASE COMPARISON'.ljust(32,b'\0');h[49:53]=(32768).to_bytes(4,'big');h[55:57]=b'\x01\x01';file=p/'test.a78';file.write_bytes(h+rom)
    def compare_core(tree):
        lib=C.CDLL(str(tree/'lib/libCipher7800Core.so.1.0.0'),mode=C.RTLD_LOCAL)
        def fn(name,args,ret=None):
            f=getattr(lib,'cipher7800_'+name);f.argtypes=args;f.restype=ret;return f
        P=C.c_void_p;create=fn('create',[],P);destroy=fn('destroy',[P]);bios=fn('set_bios_enabled',[P,C.c_int]);region=fn('set_region_policy',[P,C.c_uint]);load=fn('load_rom',[P,C.c_char_p],C.c_int);step=fn('step_frame',[P]);count=fn('frame_count',[P],C.c_uint64);inp=fn('set_inputs',[P,C.c_uint16]);copy=fn('copy_frame_argb',[P,C.POINTER(C.c_uint32),C.c_size_t],C.c_int);audio=fn('audio_read_s16',[P,C.POINTER(C.c_int16),C.c_size_t],C.c_size_t)
        result=[]
        for policy in (1,2):
            ctx=create();assert ctx
            try:
                bios(ctx,0);region(ctx,policy);assert load(ctx,os.fsencode(file));video=hashlib.sha256();pcm=hashlib.sha256();frame=(C.c_uint32*(320*240))();buf=(C.c_int16*2048)();samples=0
                for i in range(180):
                    inp(ctx,(0x10,0x0200,0)[i%3]);step(ctx);assert copy(ctx,frame,len(frame));video.update(bytes(frame))
                    while (n:=audio(ctx,buf,len(buf))):pcm.update(C.string_at(buf,n*2));samples+=n
                assert count(ctx)==180 and samples>0
                result.append((policy,video.hexdigest(),pcm.hexdigest(),samples))
            finally:destroy(ctx)
        return result
    a,b=compare_core(old),compare_core(new);assert a==b,(a,b)
    for policy,v,audio,samples in a:print(f'PASS: {"NTSC" if policy==1 else "PAL"} 180 frames, frame SHA256={v}, PCM SHA256={audio}, samples={samples}',flush=True)
    times=[[],[]];frames=600
    env=dict(os.environ,HOME=str(p/'home'),XDG_DATA_HOME=str(p/'data'),XDG_CONFIG_HOME=str(p/'config'),CIPHER7800_NO_AUDIO='1',SDL_RENDER_DRIVER='software');(p/'home').mkdir()
    # Paired, alternating order; each run starts in a fresh process.
    for order in [(0,1),(1,0),(0,1)]:
        for i in order:
            exe=(old,new)[i]/'bin/Cipher7800';start=time.perf_counter();r=subprocess.run([str(exe),str(file),'--frames',str(frames),'--unpaced'],env=env,capture_output=True,text=True,timeout=90,check=True);elapsed=time.perf_counter()-start;assert f'frames={frames}' in r.stdout,r.stdout;times[i].append(elapsed);print(f'v{("0.2","0.3")[i]} {frames} frames: {elapsed:.3f}s',flush=True)
    x,y=map(statistics.median,times);print(f'Median: v0.2 {frames/x:.2f} fps; v0.3 {frames/y:.2f} fps; throughput delta {(x/y-1)*100:+.2f}% (unpaced SDL software, render every 60 frames, audio off)')
