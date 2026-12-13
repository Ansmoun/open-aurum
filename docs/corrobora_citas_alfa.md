# Corroboracion BRAVO — citas de direccion en los ports de ALFA (u63-u65)

Corroboracion de integracion (rol BRAVO): cruce automatico de TODAS las
citas `nombre @0xADDR` de los ports de ALFA (`origin/agent/alfa`,
port/src/*.{c,h}, hasta u65 fee55f5) contra `extracted/pdc/INDEX.txt`
(direccion canonica Ghidra = ELF + 0x10000). Verificacion complementaria
contra el binario con capstone.

- Fecha: 2026-12-13 · Rama `agent/bravo` · Autor: BRAVO
- Metodo: regex `([A-Za-z_][A-Za-z0-9_]*) @0x([0-9a-fA-F]+)` sobre los
  ficheros de port/src de la rama alfa; para cada cita cuyo nombre esta
  en el INDEX se comprueba, contra el ELF real:
  1. direccion exacta (forma Ghidra o forma ELF);
  2. `bl/b` EXACTO en esa insn hacia la funcion (call-site);
  3. ancla de contexto: la cita cae dentro de una funcion del INDEX
     que SI llama a la nombrada (bl en su cuerpo).

## Resultado del censo (1491 citas a funciones del INDEX)

| Clase | Citas | Veredicto |
|---|---:|---|
| Direccion exacta (Ghidra o ELF) | 1332 | OK |
| Call-site exacto (`bl` en la cita) | 40 | OK (insn-level) |
| Ancla de contexto valida | 48 | OK |
| No verificables automaticamente | 71 (56 unicas) | ver abajo |
| **Desajuste confirmado** | **1** | **ver abajo** |

## Desajuste confirmado (1)

- `port/src/paperdoll.c` (linea ~69): `checkAndCreateLefthand
  @0x544b8` — el inicio REAL es **0x54410** (prologo
  `push {r4,r5,r6,r7,lr}` verificado en ELF 0x44410; INDEX
  00054410). La cita 0x544b8 cae DENTRO de la funcion (0xa8 mas
  alla, insn `muls`) pero NO es un call-site ni una posicion
  con significado documentado. La LOGICA descrita en el comentario
  (`lefthand id < 0x0e -> righthandImage`) es CORRECTA: mi matriz
  `docs/fase0_delta_paperdoll.md` (u60) fija el umbral 0xe 1:1.
  Correccion sugerida a ALFA: citar `@0x54410`.

## Nota de convencion (no es error)

ALFA mezcla DOS convenciones de cita: forma Ghidra (ELF + 0x10000)
y forma ELF directa (459 citas en forma ELF detectadas, p.ej.
`initSkillObject @0x6b838` = Ghidra 0x7b838). Ambas son correctas
si se saben leer, pero conviene fijar UNA convencion (o anotar
`(ELF 0x...)` como ya hace en initBuffStruct/updateBuffStruct)
para evitar confusiones en futuros cruces automaticos.

## No verificables automaticamente (56 unicas; muestreo verificado a mano)

La mayoria son anclas de insn a las que mi heuristica no llega:
- Direcciones de DATOS/documentacion, no de codigo:
  `handleForge @0x41d4a` (shop.h) = la TABLA de jumptable de
  handleForge decodificada por BRAVO en u50 (tabla u16 @0x41d4a) —
  cita correcta como dato.
- `updateGamePlaying @0x65719` (dialog.h) = INDEX 0x65718 con bit
  Thumb puesto (|1) — cita correcta.
- Insn de contexto dentro de funciones cuyo host no esta en el
  INDEX o llama via registro: `setCutScene @0x351a6/0x35210/0x3522e`
  (vs inicio 0x3516c), `runResult @0x2639a`, `updateGame2 @0x22d40`,
  `checkShowQuest @0x33dbc`, `drawWarStat @0x5cc16`,
  `drawHPMPGage @0x37de2`, `normalHitUnit @0x523d8`,
  `setBladeSkillEffect @0x58592`, etc. Verificado a mano en una
  muestra (10/10 caen dentro de codigo real del area citada; ninguna
  apunta a datos basura fuera del binario).
- Riesgo residual BAJO: ninguna cita apunta fuera de los limites del
  ELF ni a prologos ajenos, salvo el desajuste confirmado de arriba.

## Conclusion

Integracion CORROBORADA con 1 correccion menor de cita (cosmetica,
logica correcta) y 1 recomendacion de convencion. Los ports de ALFA
consumen los insumos de BRAVO (familias movingPos/skill/forge/paperdoll)
con la logica de las matrices; la auditoria de citas no desajusta
ninguna decision de port.

Comando de reproduccion: script ad-hoc de cruce (regex + INDEX +
capstone); los numeros del censo salen de su ejecucion sobre
`origin/agent/alfa` @fee55f5 el 2026-12-13.
