# Fase 0 - handleReadData @0x21360..0x2251c (u124, DESCOMPILACION COMPLETA ANTES DE PORTAR)

Fuente: extracted/lib/armeabi/libGameNDKLIB.so (PT_LOAD, Ghidra = ELF + 0x10000).
Metodo: capstone + pyelftools por bloques entre branch targets (el barrido lineal
se desincroniza en pools literales). PLTs resueltos de .rel.plt: idx 9 = memcpy
@0x1ad04, idx 10 = memset @0x1ad10, idx 12 = strcpy @0x1ad28, idx 13 = sprintf
@0x1ad34, idx 14 = __stack_chk_fail @0x1ad40, idx 8 = strlen @0x1acf8.

## Firma y cabecera

- 0x21360 push {r4-r7,lr}; r5 = GOT base 0x79eb4; canary = *(GOT 0x792f4) → sp[0xbc]
  (@0x2136a-e, verificacion @0x2250c-16 + blx 0x1ad40 @0x22516).
- r4 = *(r5 + 0xfffff440) = *(GOT 0x792f4) (slot canary; reusado como puntero a net).
- net = getNetStruct() bl 0x6b070 @0x21370 (OMITIDA red → hook; igual que u123).
- r2 = *(net + 0x810) @0x21378; si r2 <= 0x3ff (cmp 0x3ff @0x21380, bgt salta) →
  bl 0x2250c @0x21384 (salida comun interna).
- r4 = net + 0x810 @0x2138c (buffer del packet recibido).
- off0 = UTIL_ByteToInt(r4, 0) @0x6bd74 @0x21392 → sp[0x2c] (tipo del packet)
- off4 = UTIL_ByteToInt(r4, 4) @0x2139c → sp[0xc]
- off8 = UTIL_ByteToInt(r4, 8) @0x213a6 → r6
- offc = UTIL_ByteToInt(r4, 0xc) @0x213b0 → sp[0x28]
- Validacion anti-duplicado @0x213b8-d4: si net[4] >= 0 && net[4] == off0 &&
  net[8] == off4 && net[0xc] == offc → bl 0x2250c (salida; packet repetido).
- Dispatch @0x213d8-e4: r0 = off0 - 1; si r0 > 0xe → b interno 0x2250c... NO:
  bls 0x213e4 (dispatch); si fuera de rango cae en 0x213e0: bl 0x2250c?? NO —
  0x213e0 es bl 0x224c4?? CORRECCION: el desensamblado lineal da
  "0x213de: bls 0x213e4" y "0x213e0: bl 0x224c4" solapados; la lectura correcta
  es: bls (2 bytes) @0x213de-df, y @0x213e0 bl 0x224c4 SOLO se ejecuta si NO
  salta (off0 fuera 1..15) → salida comun; si salta, dispatch via
  __gnu_thumb1_case_uhi bl 0x6e9a4 @0x213e4 con tabla @0x213e8 (15 entradas).

## Tabla del switch (tabla @0x213e8, target = tabla + entrada*2)

| caso | entrada | target |
|------|---------|--------|
| 1    | 0x000f  | 0x21406 |
| 2    | 0x0078  | 0x214d8 |
| 3    | 0x00f6  | 0x215d4 |
| 4    | 0x010c  | 0x21600 |
| 5    | 0x0151  | 0x2168a |
| 6    | 0x01fd  | 0x217e2 |
| 7    | 0x0276  | 0x218d4 |
| 8    | 0x0399  | 0x21b1a |
| 9    | 0x04d8  | 0x21d98 |
| 10   | 0x051e  | 0x21e24 |
| 11   | 0x05b1  | 0x21f4a |
| 12   | 0x06f4  | 0x221d0 |
| 13   | 0x076a  | 0x222bc |
| 14   | 0x07c0  | 0x22368 |
| 15   | 0x0854  | 0x22490 |

Pool literal 0x216bc..0x21700 (case 4/5 comparten zona); 0x21a5e..0x21a80
(case 7); 0x22212..0x222bc (case 12); 0x22534..0x2258c (comun).

## Etiquetas internas (bl = salto con lr, terminan en b 0x2250c)

- 0x22290: r3 = 0xf03300; bl 0x2b334 (setPopupInfo PORTADA, hook) → b 0x224c4.
- 0x22362: *(u8*)net = 0 (strb r3=0,[r4] @0x22364) → b 0x224c4.
- 0x2248a: bl 0x6b2a0 NET_CloseSocket1(1) @0x22488-8a (r0=1 desde @0x22488) →
  b 0x224c4.
- 0x22490 (case 15): off4==4 → 0x2249c: r0=0xf; 0x2249e: r1=1; 0x224a0:
  bl 0x20914 = makeDataPacket(0xf, 1) → b 0x224c4. off4==6 → 0x224a6:
  NET_CloseSocket1(1) @0x224a8 + freeCashDungeonInfo bl 0x2626c @0x224ac +
  contador: r2 = (s8)*(GOT 0xfffff3c8→0x79aec) @0x224b6, *(GOT 0xfffff3c0→
  0x79af4)[r2*4] += 1 @0x224be-c2 → b 0x224c4. Otro off4 → b 0x224c4 directo.
- 0x224a0 (wrapper): bl 0x20914 makeDataPacket(type=r0, arg=r1) → b 0x224c4.
  Los casos llaman 0x2249e con r0=tipo y r1 ya en 1 (movs r1,#1 @0x2249e) →
  makeDataPacket(tipo, 1).
- 0x224c4 (SALIDA COMUN): net[4] = off0 (sp[0x2c] @0x224cc), net[8] = off4
  (sp[0xc] @0x224ce), net[0xc] = offc (sp[0x28] @0x224d0); trio
  setNetNoTouchTime bl 0x6b0e4 @0x224d2 + setNetEmptyPacketSendTime bl 0x6b128
  @0x224d6 + setDeadServerTime bl 0x6b16c @0x224da (mismo trio que el epilogo
  de makeDataPacket u123) → b 0x2250c.
- 0x224e0 (camino "n items" del case 12): bl 0x1fb74 (popup paquete, helper sin
  nombre) @0x224e0 + setPopupInfo con string 0x7577d @0x224e4-f0 → cae en
  0x2250c? NO: 0x224f0..0x2250b es pool; el flujo tras 0x2b334 @0x224f4
  continua en 0x2250c (retorno). CORRECCION: 0x224e0 termina en bl 0x2b334 y
  la siguiente instruccion real es 0x2250c (epilogo). Confirmado por el dump:
  0x224f0 en el pool (literal 0x5328d @0x2258c).
- 0x2250c (EPILOGO): canary check @0x2250e-16; add sp,#0xc4 @0x2251a;
  pop {r4-r7,pc} @0x2251c.

## Casos (resumen 1:1 con direcciones)

- CASE 1 @0x21406: net=getNetStruct @0x21406; r4=net; off4==4 → 0x2141c,
  off4==6 → 0x2141a→0x2148a, otro → bl 0x224c4 @0x21416.
  - 0x2141c: p = net+0x410; a=ByteToInt(p,0x14) @0x21426; b=ByteToInt(p,0x18)
    @0x21430 → r6; switch a: 0xd → popup con string 0x7549c @0x21444-4c,
    0xe → popup 0x75510 @0x21454-5a, otro → 0x21476; ambos: NET_CloseSocket1(1)
    bl 0x6b2a0 @0x21440/0x21450, strcpy(buf, str) blx 0x1ad28 @0x2145e
    (buf = *(GOT 0xfffff378→0x79b3c) @0x21448), setPopupInfo(0, -1, buf, 1,
    0xf03300) bl 0x2b334 @0x21472.
  - 0x21476: r0 = (r6 <= 0) ? 1 : 0 @0x21478-7c; bl 0x1d350
    setNothingServerSaveData @0x2147e (OMITIDA red → hook); makeDataPacket(1,1)
    via 0x224a0 @0x21486 (r0=1, r1=1).
  - 0x2148a (case 2 comparte): a=ByteToInt(net+0x410,0x14) @0x21492 → r7;
    strcpy(*(GOT 0xfffff378→0x79b3c), net+0x428) blx 0x1ad04?? NO: blx 0x1ad04
    @0x214a6 con (r0=canary_slot_ptr, r1=net+0x428, r2=a) = memcpy(*(GOT
    0x79b3c), net+0x428, a) @0x214a6; *(u8*)(0x79b3c+a)=0 @0x214b2;
    setPopupInfo(0x75569, -1, *(0x79b3c), 0x1a, 0xffad33) bl 0x2b334 @0x214c2;
    setPopupType(0x10) bl 0x29eac @0x214c8; setSelectIndex(0) bl 0x28d70
    @0x214ce; *(u8*)net=0 @0x214d2; bl 0x224c4 @0x214d4.
- CASE 2 @0x214d8: net @0x214d8 → sp[0x10]; ranking = getNetRankingStruct()
  bl 0x1d370 @0x214de → sp[0x14]; off4==4 → makeDataPacket(2,1) via
  0x2249e @0x214f6; off4==6 → 0x214fa; otro → bl 0x224c4 @0x214ee.
  - 0x214fa: a=ByteToInt(net+0x410,0x14) @0x21506 → r4; if a==5 @0x21510:
    loop 5 filas x 8 cols @0x2151c-80: v=ByteToInt(net+0x410,off) @0x21520;
    ranking[0xa0 + col*4 + fila*0x28] = v @0x2152e (r2 = sp[0x24] + col*4,
    sp[0x24] = fila*0x28 + ranking? ver sp[0x24]=sp[0x14] @0x21518 y
    sp[0x24]+=0x20 @0x21586); *(u8*)(net+0x414+fila*0x28+col+5)=0 @0x21550;
    b=ByteToInt(net+0x410,off+8) @0x21558 → ranking[0xa0+..+0x21] @0x21566;
    c=ByteToInt(net+0x410,off+0xc) @0x2156a → ranking[0xa1+..] @0x2157a;
    off += 0x10 @0x21572; cols 0..7, filas 0..4 (cmp #8 @0x2157e, cmp #4
    @0x2158a); tras el loop: setPopupType(0) bl 0x29e14 @0x215a8 +
    setGameStatusGameMenu(0x14) bl 0x29eac @0x215ae.
    Si a!=5 @0x215b4: setPopupInfo(0, -1, 0x75576, 1, 0xf03300) bl 0x2b334
    @0x215c6.
  - 0x215ca: *(u8*)net = 0 @0x215ce; bl 0x224c4 @0x215d0.
- CASE 3 @0x215d4: off4==5 → r0=3; b 0x21772 (case 5 compartido) @0x215ec-ee;
  off4==6 → 0x215f0: bl 0x1dc2c successSaveFileUpload @0x215f2 (OMITIDA →
  hook) + setPopupInfo(0,-1,0x75599,...) via 0x2166a-74 (cae en el bloque
  del case 4) + setPopupNextStepType(0) bl 0x277d8 @0x2167a + *(u8*)net=0
  @0x21684 + bl 0x224c4; off4==4 → makeDataPacket(3,1) via 0x2249e @0x215e8;
  otro → bl 0x224c4 @0x215e4.
- CASE 4 @0x21600: off4==2 → 0x21632; ==3 → 0x2165c; ==1 → 0x21612; otro →
  bl 0x224c4 @0x2160e.
  - 0x21612 (==1): *(GOT 0xfffff380→0x79b34) = 0 @0x2161a; *(GOT
    0xfffff37c→0x79b38) = offc @0x21620; *(int*)(net+0x12414) = 0 @0x21628;
    makeTempDataBuffer(off8) bl 0x6b24c @0x2162c (FALTANTE — se porta como
    helper u124 o hook); → 0x21648.
  - 0x21632 (==2): (*(GOT 0x79b34))++ @0x21638-c; makeTempDataBuffer(off8)
    @0x2163e; si offc != 0 → 0x21648: makeDataPacket(4,5) via 0x224a0
    @0x2164c; luego makeRecoverySaveData() bl 0x1d42c @0x21650 (PORTADA u119,
    se llama real) + makeDataPacket(4,6) via 0x224a0 @0x21658.
  - 0x2165c (==3): bl 0x1d4c8 successSaveFileDownload @0x2165e (OMITIDA →
    hook) + setPopupInfo(0,-1,0x755b2,1,0xf03300) @0x2166a-74 + (cae al
    comun) setPopupNextStepType(0) @0x2167a + *(u8*)net=0 @0x21684 +
    bl 0x224c4 @0x21686.
- CASE 5 @0x2168a: item = getSendGiftItem() bl 0x1f010 @0x2168a (OMITIDA →
  hook) → r4; off4==5 → 0x21732; ==6 → 0x21778; ==4 → 0x216a2; otro →
  bl 0x224c4 @0x2169e.
  - 0x216a2: a=ByteToInt(net+0x410,0x14) @0x216ae; 0xd → popup 0x7549c via
    0x21700 (NET_CloseSocket1(1) @0x21702 + setPopupInfo(0,-1,0x7549c,...)
    @0x2171e-28), 0xe → popup 0x75510 via 0x21710, otro → 0x2172c;
    luego 0x2172c: makeDataPacket(5,1) via 0x2249e @0x2172e.
  - 0x21732: a=ByteToInt(net+0x410,0x14) @0x2173e; if a==0xa @0x21742:
    item_id=(s16)*(u16*)item @0x21746-50 (ldrh+sxth); n=getSendGiftInvenIndex()
    bl 0x1efd4 @0x21748 (OMITIDA → hook); if getItemInvenType(item_id, 1)
    bl 0x62f88 @0x21758 (PORTADA) != 0: saveData((s8)*(GOT 0x79aec)) bl
    0x4cfb8 @0x21768 (PORTADA) + saveList() bl 0x494b4 @0x216c (PORTADA);
    luego makeDataPacket(5,2) via 0x224a0 @0x21774 (r0=5 @0x21770, r1=2
    @0x21772).
  - 0x21778 (==6): a=ByteToInt(net+0x410,0x14) @0x21784 → r4; NET_CloseSocket1(1)
    @0x2178e; si a >= 0 @0x21796: memset(sp+0x3c, 0, 0x80) blx 0x1ad10
    @0x2179e; setSendGiftInvenIndex(-1) bl 0x1efc4 @0x217a4 (OMITIDA → hook);
    strcpy(sp+0x3c, a==0 ? 0x755cb : 0x75630) blx 0x1ad34?? NO: blx 0x1ad28
    (strcpy) @0x217ba con r2=a; setPopupInfo(0, -1, sp+0x3c, 1, 0xfff9d7)
    bl 0x22292 @0x217cc (wrapper interno → 2b334 + salida); si a < 0 → 0x217d0:
    setPopupInfo(0, -1, 0x756cf, ...) bl 0x22290 @0x217de.
- CASE 6 @0x217e2: net @0x217e2; gift = getGetGiftListStruct() bl 0x1f614
  @0x217e8 (OMITIDA → hook) → r6; off4==4 → 0x21802, ==6 → 0x21800→0x2184e,
  otro → bl 0x224c4 @0x217fc.
  - 0x21802: a=ByteToInt(net+0x410,0x14) @0x21808; 0xd/0xe → popup 0x7549c/
    0x75510 via 0x2b334 @0x21844 (con NET_CloseSocket1(1) @0x2181e/0x2182e);
    luego makeDataPacket(6,1) via 0x2249e @0x2184a.
  - 0x2184e: parse_gift_list(net, gift, &sp[0x38]) bl 0x1d018 @0x21854
    (helper sin nombre, ver abajo); b=ByteToInt(net+0x410, sp[0x38]) @0x21860
    → r7; memcpy(*(GOT 0xfffff378→0x79b3c), net+0x414+sp[0x38], r7) blx
    0x1ad04 @0x2187a; *(u8*)(0x79b3c+r7)=0 @0x21882; setPopupInfo(0x75569,
    0xfff9d7, *(0x79b3c), 0x1a, 0xffad33) bl 0x2b334 @0x21896;
    if gift[0] == 0 @0x218a0 → setPopupType(0) bl 0x29e14 @0x218a4;
    if gift[8] <= 0 @0x218ac: setPopupInfo(0,-1,0x75749,1,0xf03300) @0x218be
    + NET_CloseSocket1(1) via 0x2248a @0x218c4; luego changeInGameMenu(0xd, 1)
    bl 0x2cbb0 @0x218cc (PORTADA) + popup via 0x22362: *(u8*)net=0 @0x22364 →
    0x224c4.
- CASE 7 @0x218d4: net → sp[0x10] @0x218d8; gift=0x1f614 @0x218da; off4==4 →
  makeDataPacket(7,1) @0x218f6; ==6 → 0x218fa; otro → bl 0x224c4 @0x218ee.
  - 0x218fa: parse_gift_list(net, gift, &sp[0x38]) bl 0x1d018 @0x218fe;
    memset(sp+0x3c, 0, 0x6a) @0x2190e; p=net+0x410 @0x21918;
    id=ByteToShort(p, sp[0x38]) bl 0x6bd9e @0x2191e → sp[0x14]; sp[0] (u16)
    = *(u16*)sp @0x21928-2a?? NO: ldrh r3,[sp,#0x14]; strh r3,[sp,#0x3c] —
    sp[0x3c] (u16) = id @0x21928-2a; si id < 0 → 0x21ade (popup 0x75768 +
    gift[4]=0 @0x21afa + setSelectIndex(0) @0x21afe + saveData/saveList
    @0x21b0a-e + *(u8*)net=0 @0x21b14 + bl 0x224c4);
    lvl=ByteToShort(p, sp[0x38]+2) @0x21936 → sp[0x24]; sp[0x3e] (u16) =
    *(u16*)sp[0x24]?? NO: ldrh r1,[r1(=0x24),r0(sp)] @0x21940 → strh
    [sp,#0x3e] @0x21946 (copia el halfword 0x24 de la pila);
    sp[0x40] (u8) = *(u8*)(net+0x414+sp[0x38]+5) @0x2194c-56;
    3 shorts: for i in 0..2: v=ByteToShort(p, sp[0x38]+5+2i)?? NO:
    r4=sp[0x38]+5 @0x21944; loop @0x2195e-72: v=ByteToShort(p,r4) @0x21962;
    sp[0x3c+6+2i] = v @0x2196c; r4+=2; r5+=2 hasta 6 → 3 shorts.
    sp[0x48] (u8) = *(u8*)(net+0x414+sp[0x38]+0x1b) @0x2197c-86;
    sp[0x4a] = ByteToShort(p, sp[0x38]+0xc) @0x2198c-96;
    sp[0x4c] = ByteToShort(p, sp[0x38]+0xe) @0x2199c-a2;
    sp[0x4e] (u8) = *(u8*)(net+0x414+sp[0x38]+0x84*8=0x420+?) — corr: r3 =
    r4(net+0x414+sp[0x38]) + 0x84<<3=0x420 @0x219a4-a8; ldrb → sp[0x4e]
    @0x219ac-b0;
    sp[0x50] = ByteToShort(p, sp[0x38]+0x11) @0x219b2-c2;
    sp[0x52] = ByteToShort(p, sp[0x38]+0x13) @0x219c6-d0;
    6 bytes: for i in 0..5: sp[0x3c+0x18+i] = *(u8*)(net+0x425+sp[0x38]+i)
    @0x219d4-e6 (literal 0x425 @0x21aa0);
    nombre: len=ByteToInt(p, sp[0x38]+0x27) @0x219ee-a18 → r4 (nota: r1 =
    sp[0x38]+0x27 @0x219ee); memcpy(sp+0x66, net+0x414+sp[0x38]+0x43b, len)
    blx 0x1ad04 @0x21a2e (literal 0x43b @0x21aa4); sp[0x3c+0x28+len+2] = 0
    @0x21a3e (strb r2=0,[r3,#2] con r3=sp+0x3c+len+0x28); sp[0x38] =
    sp[0x38]+0x2b+len @0x21a3c.
    idx = getItemInvenType(id) bl 0x62930 @0x21a44 (PORTADA); si idx==0 →
    0x21a52 (usa slot del HUD: r1 = (s8)*(GOT 0xfffff444→0x79af0) @0x21a56-8,
    r4 = *(GOT 0xfffff434→0x79ae8) @0x21aba); si idx==2 → 0x21ab0 (r1 = (s8)
    *(GOT 0xfffff45c→0x79b18) @0x21ab6, r4 = *(GOT 0xfffff460→0x79b1c)
    @0x21aba); otro → 0x21ade (popup fallo).
    slot = searchEmptyIdx(r4, r1) bl 0x627ae @0x21abe (PORTADA);
    putItemToInven(id, lvl, (s8)sp[0x18]?? — r2 = (s8)sp[0x18] @0x21ac8-aca
    (ldrsh/sxth de sp[0x18])) bl 0x65178 @0x21ace (PORTADA);
    memcpy(inventario + slot*0x6a, sp+0x3c, 0x6a) blx 0x1ad04 @0x21ada.
- CASE 8 @0x21b1a: net → sp[0x10]; off4==4 → 0x21b30, ==6 → 0x21d54, otro →
  bl 0x224c4 @0x21b2a.
  - 0x21b30: createCashItemListStruct() bl 0x1f9fc @0x21b30 (OMITIDA → hook);
    n=ByteToInt(net+0x410,0x14) @0x21b40 → *(GOT 0xfffff450→0x79b04) @0x21b4c;
    loop i in 0..n-1 @0x21bee-f4: base = 0x18 + i*0x2c (r5 empieza 0x18
    @0x21b4a, += 0x424?? NO: r5 += 0x424?? — literal 0x424 @0x21e50 se suma
    a r5 @0x21bca?? NO: adds r5,r5,r1 con r1=0x424 @0x21bca... eso es el
    stride del sprintf; stride real del loop: r5 += 0x2c @0x21d08);
    cash = getCashItemListTempStruct() bl 0x1fa18 @0x21b52;
    cash[i*4] = ByteToInt(net+0x410, base) @0x21b62;
    cash[(i+0x1e)*4] = ByteToInt(net+0x410, base+4) @0x21b78;
    cash[(i+0x3c)*4] = ByteToInt(net+0x410, base+8) @0x21b90;
    cash[(i+0x5a)*4] = ByteToInt(net+0x410, base+0xc) @0x21ba8;
    v=ByteToInt(net+0x410, base+0x10) @0x21bb0 → r4;
    memcpy(cash + ((i+0xf)<<5)?? NO: r3 = (i+0xf)<<5 @0x21bc8 = (i+0xf)*32;
    memcpy(cash + r3, net+0x414+base+0x14, 0x424?? — r1 = net + (r5+0x424)
    @0x21bcc?? — CORRECCION: r1 = sp[0x10] + r5 + 0x424?? El literal 0x424
    @0x21e50: ldr r1,[pc] = 0x424 @0x21bc0; adds r5,r5,r1 @0x21bca →
    r5 += 0x424?? eso rompe el stride 0x2c... RELECTURA: adds r5, r5, r1
    donde r1 = 0x424 @0x21bc0-2... y luego r1 = net + r5 @0x21bcc. Hmm —
    entonces r5 = base + 0x424 y r1 = net + base + 0x424; y al final
    r5 = sp[0x14] + r4 @0x21bea = base+0x14+v. El += 0x2c @0x21d08 aplica
    sobre r5 = base+0x14+v+0x2c. NO cuadra con el inicio 0x18 del siguiente
    loop... PENDIENTE de re-verificar con el binario en el port (marca:
    re-ler 0x21bb6-21bee).
  - 0x21d54 (==6): a=ByteToInt(net+0x410,0x14) @0x21d5e → r6; memcpy
    (*(GOT 0x79b3c), net+0x428, a) @0x21d74; *(u8*)(0x79b3c+a)=0 @0x21d80;
    setPopupInfo(0x75569, 0xfff9d7, *(0x79b3c), 0x1a, 0xffad33) @0x21d90;
    changeInGameMenu(0xe, 1) via 0x221c4 @0x21d96 (r0=0xe @0x21d94, r1=1
    @0x221c4, bl 0x2cbb0 @0x221c6); *(u8*)net=0 @0x21d9c?? — en 0x221ca:
    strb r5(=0),[sp[0x10]] → net[0]=0; b 0x224c4.
- CASE 9 @0x21d98: off4==4 → makeDataPacket(9,1) @0x21dac-e; ==6 → 0x21db0;
  otro → b 0x224c4 @0x21da8.
  - 0x21db0: a=ByteToInt(net+0x410,0x14) @0x21db8; si a > 4 (bhi @0x21dbe)
    → 0x21e1e; si a <= 4: bl 0x6e990 @0x21dc4 (OMITIDA red, sin fila —
    hook; retorna algo usado como n = r0+r0 @0x21dc8); r1=-1;
    0x1fb74() bl @0x21dce (popup paquete); setPopupInfo(0,-1,0x7577d,...)
    @0x21dd2-e2; saveData((s8)*(GOT 0x79aec)) @0x21dee; saveList() @0x21df2;
    → 0x21e1e: *(u8*)net = 0 @0x21e20; b 0x224c4.
  - (0x21df8/0x21dfe/0x21e04/0x21e0a: 4 strings 0x75796/0x757e9/0x75840/
    0x758b8 para popup — camino inalcanzable desde 0x21db0? son targets de
    un switch no visto: pertenecen al case 10/11 ==6 con a in 0..3).
- CASE 10 @0x21e24: off4==4 → 0x21e80; ==6 → 0x21ec6; otro → b 0x224c4
  @0x21e32.
  - 0x21e80: a=ByteToInt(net+0x410,0x14) @0x21e88; 0xd → popup 0x7549c
    @0x21e96-eb4 (NET_CloseSocket1(1) + setPopupInfo), 0xe → popup 0x75510
    @0x21ea6-eb4; luego makeDataPacket(0xa,1) via 0x2249e @0x21ec4 (r0=0xa).
  - 0x21ec6: a=ByteToInt(net+0x410,0x14) @0x21ece; si a > 4 → b 0x22488
    (NET_CloseSocket1(1) @0x2248a) @0x21ed6; si a <= 4: bl 0x6e990 @0x21ed8
    (r1 = a?? — r1 ya tiene el valor de retorno parcial: cmp r1,#0x24
    @0x21ede — el patrón real: r0=0x6e990(); r3=r0-4; cmp r1,#0x24 —
    PENDIENTE re-verificar); setPopupType(0) bl 0x29e14 @0x21ee4;
    swap: r0 = *(GOT 0xfffff464→0x79b20) @0x21eee; r0[0x1c] = r0[0x20];
    r0[0x24] = r0[0x28] @0x21ef0-f6; setUnitStatus() bl 0x58df0 @0x21ef8
    (PORTADA); *(GOT 0xfffff468→0x79b24) = 0x12 (strb) @0x21f04;
    *(GOT 0xfffff46c→0x79b28) = 0x1e @0x21f0c; setGamePlayStatus(2)?? NO:
    bl 0x22850 @0x21f0e con r0 previo (movs r0,#2 falta — r0 = retorno de
    0x22850?? RELECTURA: movs r2,#0x1e @0x21efe era para str; setGamePlayStatus
    recibe r0 = 0x22850 caller con r0 = ... PENDIENTE); setGameStatusGamePlaying
    bl 0x4a8c4 @0x21f14 con r0=1 @0x21f12; b 0x22488 (cierra socket).
  - (0x21f1a-0x21f48: 4 popups 0x75796/0x757e9/0x75840/0x758b8 → 0x22482:
    setPopupInfo(0,-1,str,1,0xf03300) → 0x22488 cierra socket.)
- CASE 11 @0x21f4a: igual que CASE 8 (mismo cuerpo de parsing cash/packages
  @0x21f5e-0x2217a) con off4==6 → 0x22182: igual que 0x21d54 pero
  changeInGameMenu(0x10, 1) @0x221c2-c6 (r0=0x10 @0x221c2).
- CASE 12 @0x221d0: off4==4 → makeDataPacket(0xc,1) @0x221e4-6; ==6 → 0x221e8;
  otro → b 0x224c4 @0x221e0.
  - 0x221e8: a=ByteToInt(net+0x410,0x14) @0x221f0 → r6; r6==0 → 0x221fe;
    r6==1 → 0x222a2; otro → b 0x224c4 @0x222b6?? NO: 0x221fa bne 0x222b6 →
    0x222b6: (perteneciente al case 13 header!) — CORRECCION: 0x222b6 es
    "movs r3,#0; strb r3,[r7]; b 0x224c4" = net[0]=0 y salida (r7=net del
    case 12? el case 13 usa r4). PENDIENTE: el bne @0x221fa salta a 0x222b6
    que hace net[0]=0 + salida. OK.
  - 0x221fe (a==0): idx=getSelectIndex() bl 0x28d80 @0x221fe (PORTADA);
    cash=getCashItemListTempStruct() @0x22204; r4 = cash[(idx+0x3c)*4]
    @0x2220a-c → sp[0x10] (total?); b 0x2229a: loop i (r6) 0..sp[0x10]-1
    @0x2229a-e: cuerpo 0x2225c-98: r0 = *(GOT 0xfffff434→0x79ae8) @0x22268;
    r1 = (s8)*(GOT 0xfffff444→0x79af0) @0x2226e; itemUseFirstIdx(r0, r1, r2=0x311)
    bl 0x65344 @0x22270 (FALTANTE — hook o port futuro); r2 = r0;
    useItem(0x311, r4, r2) bl 0x63150 @0x2227a (FALTANTE — hook o port
    futuro); si retorna != 0 @0x2227e → 0x22298 (siguiente iter);
    si == 0: setPopupInfo(0, -1, 0x7590f, 1, 0xf03300) via 0x22290 @0x22292
    + salida.
  - 0x222a2 (a==1): setPopupInfo(0, -1, 0x75796, r6(sp[4]=1), 0xf03300)
    @0x222a2-b2; net[0]=0 @0x222b8; b 0x224c4.
- CASE 13 @0x222bc: off4==4 → 0x222d0; ==6 → 0x22316; otro → b 0x224c4
  @0x222cc.
  - 0x222d0: a=ByteToInt(net+0x410,0x14) @0x222d8; 0xd → popup 0x7549c
    @0x222e6-30e; 0xe → popup 0x75510 @0x222f6-30e; otro → 0x22312:
    makeDataPacket(0xd,1) via 0x2249e @0x22314.
  - 0x22316: createCashDungeonStruct() bl 0x208e8 @0x22316 (OMITIDA → hook);
    cd = getCashDungeonTempStruct() bl 0x20904 @0x2231a; cd[2] = *(u8*)
    (net+0x424) @0x22320-2; cd[3] = *(u8*)(net+0x425) @0x22328-2c; cd[0] =
    *(u8*)(net+0x426) @0x22332-6; cd[1] = *(u8*)(net+0x427) @0x22338-40;
    cd[8] = ByteToInt(net+0x410, 0x18) @0x2234e-56 (str [r5,#8]); (r1=1
    @0x22354 sobra? movs r1,#1 antes de str r0,[r5,#8] — r1 no usado por
    str; es preparacion de 0x2cbb0? NO — changeInGameMenu(0x12, 1): movs
    r0,#0x12 @0x22358; bl 0x2cbb0 @0x2235a; r1=1 @0x22354 ya puesto);
    handleCashDungeonQuestion() bl 0x2118c @0x2235e (OMITIDA → hook);
    net[0]=0 via 0x22362 @0x22364 → salida.
- CASE 14 @0x22368: play = getCashDungeonPlayStruct() bl 0x50d90 @0x2236e
  (OMITIDA → hook) → r7; off4==4 → makeDataPacket(0xe,1) @0x22382-4; ==6 →
  0x22386; otro → b 0x224c4 @0x2237e.
  - 0x22386: a=ByteToInt(net+0x410,0x14) @0x22392 → r6?? (r0); si a > 4 →
    b 0x22488 (cierra socket) @0x2239a; si a <= 4: bl 0x6e990 @0x223a0
    (r3 = ldrsh [r0,-1]?? PENDIENTE re-verificar; r2 almacenado en
    [r4,#0x54] @0x223a6 — escritura al struct play?); b=ByteToInt(net+0x410,
    0x18) @0x223ac-e → sp[0x14]; memcpy(*(GOT 0x79b3c), net+0x42c, b)
    @0x223bc-c2 (literal 0x42c @0x22558); *(u8*)(0x79b3c+b)=0 @0x223cc;
    setPopupInfo(0x75569, 0xfff9d7, *(0x79b3c), 0x1a, 0xffad33) @0x223dc;
    if (s8)cd[4] == 2 @0x223e4-ea (cd = getCashDungeonTempStruct @0x223e0):
    removeItemFromInven(0x313, 1) bl 0x6301c @0x223ec-f0 (PORTADA);
    saveData((s8)*(GOT 0x79aec)) @0x223fa-fc; saveList() @0x22400;
    *(u16*)(play+2) = *(u16*)(*(GOT 0xfffff470→0x79b2c)) @0x2240a-c;
    r6 = *(GOT 0xfffff464→0x79b20) @0x22410; unit = r6[0] @0x22412;
    play[4] = *(u16*)(unit+0x92) @0x22418-1c; play[6] = *(u16*)(unit+0x94)
    @0x2241e-22; play[0] = 1 @0x22426; *(u16*)(unit+0x92) = 0xc7 @0x2242e-30;
    play-related: r4 = unit+0x92; v1 = cOtP(0x1b) bl 0x60d04 @0x22432 (PORTADA)
    → *(u16*)r4 = v1 @0x22436; v2 = cOtP(0x2e) @0x2243a-c → *(u16*)(unit+0x94)
    = v2 @0x22442; setUnitStatus(*(GOT 0x79b20)[0], 0) bl 0x58df0 @0x22448;
    initCashDungeonMonsterCount() bl 0x25afc @0x2244c (OMITIDA → hook);
    setGamePlayStatus(2) bl 0x22850 @0x22450-2; setGameStatusGamePlaying(0)
    bl 0x4a8c4 @0x22456-8; freeCashDungeonStruct() bl 0x208cc @0x2245c;
    b 0x22488 (cierra socket).
  - (0x22462-0x22480: 4 popups 0x75796/0x757e9/0x75840/0x758b8 → 0x22482
    setPopupInfo → 0x22488 cierra socket.)
- CASE 15/DEFAULT @0x22490: ver "Etiquetas internas" arriba. Default
  (off0 fuera 1..15) → bl 0x224c4 @0x213e0.

## Helpers sin nombre (PORTAR como helpers de save.c)

- 0x1d018 parse_gift_list(net, dest, &cursor) @0x1d018..0x1d100:
  p = net+0x410; off = *cursor;
  dest[8] = ByteToInt(p, off); dest[0xc] = ByteToInt(p, off+4); off += 8;
  for i in 0..dest[0xc]-1:
    dest[0x28 + 4i] = ByteToInt(p, off)          (@0x1d04c-52)
    len = ByteToInt(p, off+4)                    (@0x1d058)
    memcpy(dest + 0x10 + 5i, net + 0x418 + off + 8, len)  (@0x1d07e, PLT 9)
    dest[0x10 + 5i + len] = 0                    (@0x1d08e)
    off2 = off + 8 + len
    dest[0x3c + 4i] = ByteToInt(p, off2)         (@0x1d0a0-6)
    dest[0x50 + 4i] = ByteToInt(p, off2+4)       (@0x1d0ac)
    len2 = ByteToInt(p, off2+8)                  (@0x1d0b2)
    memcpy(dest + 0x68 + 32i, net + 0x418 + off2 + 0xc, len2) @0x1d0d6
      (literal 0x41c @0x1d104 = 0x418 + 4?? — r1 = off2 + 0x41c con
       sp[0x10] = off2 + 0xc: r1 = (off2+0xc) + 0x418 = off2 + 0x424 @0x1d0cc-d4;
       RE-CORRECCION: r1 = sp[0x10](off2+0xc) + 0x41c... 0x41c = 0x418 + 4;
       memcpy src = net + off2 + 0xc + 0x418 = net + 0x424 + off2. OK.)
    dest[0x68 + 32i + len2] = 0                  (@0x1d0e6)
    off = off2 + 0xc + len2                      (@0x1d0ee)
  *cursor = off @0x1d0fe; return (void).
  Estructura dest: [8]=count0 (usado por case 6 @0x218a8), [0xc]=count,
  [0x10 + 5i]=nombre corto (4+NUL), [0x28+4i]=int, [0x3c+4i]/[0x50+4i]=ints,
  [0x68+32i]=nombre largo (31+NUL).
- 0x1fb74 package_popup() @0x1fb74..0x1fce6:
  idx = getSelectIndex() bl 0x28d80 @0x1fb82; cash = 0x1fa18 @0x1fb88;
  pkg = cash[idx*4] @0x1fb8e; item = cash[(idx+0x1e)*4] @0x1fb9a → sp[8];
  memset(sp+0x10, 0, 0x6a) @0x1fba4; rc = checkPackageItem(pkg) bl 0x666bc
  @0x1fbaa (OMITIDA → hook);
  rc == 0 → putItemToInven((s16)pkg, (s16)cash[(idx+0x1e)*4] ldrsh @0x1fbbe,
    0) bl 0x65178 @0x1fbc4 (r2 = rc = 0) → fin.
  rc != 0 → sp[0x10] (u16) = pkg @0x1fbd0; sp[0x12] (u16) = sp[8] @0x1fbd4;
  idx2 = idx + 0xf @0x1fbd2; strcpy(sp+0x3a, cash + (idx2<<5)) blx 0x1ad28
  @0x1fbe2 (strcpy, PLT 12); pkglist = getPackageItemTempStruct() bl 0x1fb64
  @0x1fbee; n = 0x666d0(pkg) bl @0x1fbe8 (OMITIDA sin fila → hook);
  5 llamadas a 0x666ec(sp+0x10, slot, pkglist[(n+A)*4+4], pkglist[(n+B)*4])
  con (slot,A,B) = (0,4,0xa) (1,0xe,0x14) (2,0x18,0x1e) (3,0x22,0x28)
  (4,0x2c,0x32) @0x1fc0c/0x1fc30/0x1fc54/0x1fc78/0x1fc9a (0x666ec OMITIDA
  sin fila → hook);
  inv = *(GOT 0x792e8) @0x1fca8; slot = searchEmptyIdx(inv, (s8)*(GOT
  0x792f8)) bl 0x627ae @0x1fcb0 (PORTADA); putItemToInven((s16)sp[0x10],
  (s16)sp[0x12], 0) bl 0x65178 @0x1fcc4; memcpy(inv + slot*0x6a, sp+0x10,
  0x6a) blx 0x1ad04 @0x1fcd2; canary + return.
- 0x22290/0x22292: wrapper setPopupInfo(0, -1, str, 1, 0xf03300) + salida
  (ver etiquetas internas).

## Externos clasificados (hooks salvo indicacion)

OMITIDA (red) → hook (NULL = no-op): 0x1d350 setNothingServerSaveData,
0x1d370 getNetRankingStruct, 0x1dc2c successSaveFileUpload, 0x1d4c8
successSaveFileDownload, 0x1f010 getSendGiftItem, 0x1efd4
getSendGiftInvenIndex, 0x1efc4 setSendGiftInvenIndex, 0x1f614
getGetGiftListStruct, 0x1f9fc createCashItemListStruct, 0x1fa18
getCashItemListTempStruct (ya en SaveCtx u123), 0x1fb48
createPackageItemStruct, 0x1fb64 getPackageItemTempStruct, 0x6b2a0
NET_CloseSocket1, 0x6b1b0 setNetHandleResult, 0x2626c freeCashDungeonInfo,
0x25afc initCashDungeonMonsterCount, 0x208cc freeCashDungeonStruct, 0x208e8
createCashDungeonStruct, 0x2118c handleCashDungeonQuestion, 0x50d90
getCashDungeonPlayStruct, 0x666bc checkPackageItem, 0x666d0 (sin fila),
0x666ec (sin fila), 0x6e990 (sin fila), 0x6b070 getNetStruct (ya hook),
0x6b0e4/0x6b128/0x6b16c trio (ya hook u123), 0x6b6bc handleReadData1 (con
caller @0x6b810 en bloque OMITIDA netCloseSocket).
PORTADAS cross-modulo → hook (cablear COORD): 0x29e14 setPopupType (boot),
0x29eac setGameStatusGameMenu (boot), 0x277d8 setPopupNextStepType (popup),
0x2b334 setPopupInfo (combat), 0x28d70 setSelectIndex (ingamemenu), 0x28d80
getSelectIndex (shop, ya hook u123), 0x2cbb0 changeInGameMenu (ingamemenu),
0x4cfb8 saveData (zone), 0x494b4 saveList (zone), 0x58df0 setUnitStatus
(blade), 0x60d04 cOtP (camera), 0x627ae searchEmptyIdx (inventory),
0x65178 putItemToInven (inventory), 0x62f88 getItemInvenType (inventory),
0x6301c removeItemFromInven (inventory), 0x22850 setGamePlayStatus (boot),
0x4a8c4 setGameStatusGamePlaying (audio).
FALTANTES usados (NO portados aun): 0x65344 itemUseFirstIdx, 0x63150 useItem
(solo case 12 a==0), 0x6b24c makeTempDataBuffer (case 4; FALTANTE en fila
350 — se decide en u124 si se porta como helper o hook).
Helpers propios ya en save.c: 0x6bd74 UTIL_ByteToInt (save_util_byte_to_int
u119), 0x6bd9e UTIL_ByteToShort (nuevo, trivial: (s8)p[off]<<8 | p[off+1]),
0x20914 makeDataPacket (u123), 0x1d42c makeRecoverySaveData (u119).

## Callers

- 0x21360 handleReadData: SIN callers bl directos en .text 0x1ad00..0x6f000
  (escaneo de encodings BL Thumb-2, /tmp/u124_bl.py). Es el handler de
  packets recibidos del bloque de red OMITIDA.
- 0x6b6bc handleReadData1: 1 caller @0x6b810 (dentro de netCloseSocket
  0x6b69a, OMITIDA red). handleReadData1: getNetworkP bl 0x6e3e8 @0x6b6ca;
  si *(net+0xc1c) > 0x3ff @0x6b6d6 → salir; 5 byteToInt @0x6be10 (variante
  local de ByteToInt con cursor en pila: r1 = &cursor); valida contra
  net[8/0xc/0x10] @0x6b714-2a; *(int*)(net+0x818) = 0x14 @0x6b72e-30; si
  primer campo == 0 → getStartDataP bl 0x6b3a0 @0x6b736 (PORTADA u121)...
  (resto pendiente de dump fino si se porta; no prioritario).

## PENDIENTES de re-verificar contra el binario antes del port (marcados)

1. Case 8/11 loop de cash items: stride y semantica del literal 0x424 en
   0x21bb6-0x21bee (r5/r1/sp[0x14]).
2. Case 10/14: semantica exacta de bl 0x6e990 y los swaps *(GOT 0x79b20)
   (0x21ed8-0x21f18 y 0x223a0-0x22460).
3. Case 7: los dos halfwords intermedios sp[0x3e] @0x21940-6 y el byte
   sp[0x40] @0x2194c-56 (orden exacto).
4. Case 12: el bne @0x221fa → 0x222b6 (net[0]=0).
