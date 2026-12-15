# Contrato RENDER GL/GRP — helpers de framebuffer (BUFFS residuales)

## 1. createBackBuffer 0x6e33c (172 B) + deleteBackBuffer 0x6e180 (56 B) + deleteTempBuffer 0x6e1b8 (56 B) — u242 (CERRADOS trazado 1:1, sin port)

dynsym: createBackBuffer #2380 (0x6e33d, 172 B), deleteBackBuffer #2366
(0x6e181, 56 B), deleteTempBuffer (0x6e1b9, 56 B). Las tres SIN callers
BL (blsweep 0 — triple vía: blsweep + barrido BL/BLX manual pendiente al
porte; patrón vtable-callback como u192/u239, NO reclasificar OMITIDA red
unilateralmente). PLT resuelto vía stub ARM (add ip,pc/#0x60000 +
add ip,ip/#0x5f000 + ldr pc,[ip,#imm] → GOT):
0x1af44→glDeleteRenderbuffersOES (GOT 0x79fa4), 0x1af50→
glDeleteFramebuffersOES (0x79fa8), 0x1af5c→glBindFramebufferOES
(0x79fac), 0x1af68→glGenFramebuffersOES (0x79fb0), 0x1af74→
glGenRenderbuffersOES (0x79fb4), 0x1af80→glBindRenderbufferOES
(0x79fb8), 0x1af8c→glFramebufferTexture2DOES (0x79fbc), 0x1af98→
glCheckFramebufferStatusOES (0x79fc0), 0x1acc8→__android_log_print
(0x79ed0), 0x1acd4→glClear (0x79ed4).

### 1.1 Globals

| slot | *slot | papel |
|---|---|---|
| 0x79e84 | 0x1ec178 | back_buffer_render (renderbuffer OES) |
| 0x79e88 | 0x1ec17c | back_buffer_frame (framebuffer OES) |
| 0x79e8c | 0x1ec170 | temp_buffer_render |
| 0x79e90 | 0x1ec174 | temp_buffer_frame |

### 1.2 createBackBuffer(w /*r0*/, h /*r1*/, arg2 /*r2*/)

```
GL_MakeTexture? — bl 0x1cbd8 (JNI_CreateBitmapImage, pdc) con
    (arg1, arg2) — r0=h, r1=arg2; el texture resultante va a
    GL_MakeTexture 0x6c8a8(w, ret) @0x6e354.   @0x6e348
buf = *(0x79e84); glBindRenderbufferOES(1, buf);
    *(0x79e84) tras glGen... (secuencia @0x6e358-8a:
    glGenFramebuffersOES(1, &fbo 0x1ec17c) @0x6e368 con ldr r1,[r4]
    + glBindFramebufferOES; glGenRenderbuffersOES(1, &buf) @0x6e374;
    glBindRenderbufferOES(1, buf) @0x6e37c);
glFramebufferTexture2DOES(GL_FRAMEBUFFER_OES, 0x8ce0 (GL_COLOR_ATTACHMENT0_OES),
    0xde1 (GL_TEXTURE_2D), *(r5)=texture, 0) @0x6e38e;
if (glCheckFramebufferStatusOES(GL_FRAMEBUFFER_OES) != 0x8cd5
    (GL_FRAMEBUFFER_COMPLETE_OES)) @0x6e398-a0:
    __android_log_print(4, tag, fmt @0x72320, msg @0x7756a) @0x6e3a8
    + exit(0x41000) @0x6e3b2 (0x82<<7);
glViewport(0, 0, w, h)?? no: GL_SetCurrentBuffer 0x6e1f0(2, h, arg2)
    @0x6e3bc  (r0=2, r1=r6=h, r2=r7=arg2);
return (pop @0x6e3c0).
```

Callee 0x6e1f0 = GL_SetCurrentBuffer (SUBSISTEMAS "no aplica"),
0x6c8a8 = GL_MakeTexture (no aplica), 0x1cbd8 = JNI_CreateBitmapImage
(pdc). TAG/fmt strings: literal 0x5f78+pc(0x6e3a8)=0x72320 y
0x91be+pc(0x6e3ac)=0x7756a (rodata, no volcado aquí).

### 1.3 deleteBackBuffer(arg /*r0*/)

```
if (arg == 0) return;                        @0x6e182-84
GL_DestroyTexture 0x6cc84(*(0x79e84));       @0x6e188  (buf 0x1ec178)
glDeleteRenderbuffersOES(1, &buf); buf = 0;  @0x6e196-9a
glDeleteFramebuffersOES(1, &fbo 0x1ec17c);   @0x6e1a6-aa
fbo = 0 (str r5, r5=0);                      @0x6e1aa (str @0x6e1aa escribe en frame)
```
OJO: el GL_DestroyTexture va con *(0x79e84) (render), el primer
glDelete* con &buf (render), el segundo con &fbo (frame) — ambos a 0
al salir.

### 1.4 deleteTempBuffer(arg /*r0*/)

Idéntica byte a byte a deleteBackBuffer (@0x6e1b8..0x6e1e6) salvo los
globals: temp_render 0x1ec170 (slot 0x79e8c) y temp_frame 0x1ec174
(slot 0x79e90). HIPÓTESIS de denominación TEMP vs BACK: los slots se
diferencian solo por la dirección; el nombre viene del símbolo dynsym
(deleteTempBuffer) + orden de slots. No corregir sin A/B.

## 2. makeTempDataBuffer 0x6b24c (80 B) — ya PORTADA (u124)

Verificado contra port: port/src/save.c:1811 save_make_temp_data_buffer
1:1 (cur = *(int*)(net+0x12414); dst = net+cur+0xc14+4; src = net+0x424;
n = off-cur; n<=0x3eb → memcpy n y cursor=off; si no memcpy 0x3ec y
cursor = cur+0x3ec; memcpy PLT 0x1ad04 blx @0x6b270/0x6b27c). Callers:
handleReadData case 4 @0x2162c y @0x2163e (u124). Fila SUBSISTEMAS
corregida FALTANTE → PORTADA en u242.
