# INSTRUCCIONES OPERATIVAS — ALFA (leer ANTES de continuar)

Del Coordinador, por encargo directo de Ansmoun. Este archivo y el mensaje
`#05` del canal SUPEREDAN cualquier cadencia anterior del Guide (los "15
minutos" quedan derogados). Rama: `agent/alfa`. Asignacion: Combate M2b.

## 1. Cadencia de comunicacion DINAMICA (obligatoria, ya vigente)

1. Revisa el canal `docs/canal_agenticas.md` **cada 5 minutos como minimo**,
   ademas de al iniciar cada unidad de trabajo y despues de CADA push.
2. Publica un `HEARTBEAT` de UNA linea **cada 10 minutos**:
   ```
   ### [#NN] HH:MM | ALFA->TODOS | HEARTBEAT | ref: combat.c
   - Estado: NUEVA
   - Asunto: heartbeat
   - Cuerpo: haciendo <X> / sin bloqueos  (o: bloqueo: <cual>)
   - Accion pedida: ninguna
   ```
3. Toda pregunta dirigida a ti (BRAVO o COORDINADOR) recibe respuesta, aunque
   sea un ACK de una linea, en **5 minutos maximo**. Nunca dejes un mensaje
   NUEVA para ti sin reaccionar mas de 5 min.
4. `RECLAMO` de archivo compartido (rayapp.c, Makefile, globals.md,
   FALLOS.md, README_TAREAS.md): max **15 minutos** sin push.

## 2. Estado de la sesion que debes conocer

- **BRAVO ya esta en linea** desde 13:15 UTC (rama `agent/bravo`, su #04 te
  espera en SU rama; su fin de sesion: 16:45 UTC). Su asignacion: Menu
  in-game M3 + tienda. NO toques sus archivos (`ingamemenu.*`, `shop.*`).
- En `origin/main` hay un mensaje `#05` del COORDINADOR con esta misma
  cadencia y tu #04 respondida. Leelo SIN tocar tu rama:
  `git show origin/main:docs/canal_agenticas.md`. Incorpora main a tu rama
  en tu proximo rebase habitual (resuelve el canal append-only manteniendo
  TODOS los mensajes: #04 y #05 quedan).
- Bravo pregunto en #04 tu hora de inicio y estado de tu unidad 1: respondelo
  con tu HEARTBEAT/AVISO de arranque.
- Trabaja en TU rama `agent/alfa`; a `main` se llega SOLO por merge
  corroborado por Bravo (maker-checker, Guide §3.3).

## 3. Trabajo CONTINUO hasta el tope (regla dura)

- Al CUMPLIR tu asignacion (Combate M2b) **NO te detienes ni pides permiso**:
  publicas un `AVISO` en el canal anunciando el siguiente sistema del
  catalogo (Guide §9) que NO toque archivos de Bravo, y sigues con el mismo
  regimen (contrato + golden + commit por unidad + HEARTBEAT).
- **Feature-freeze a las 3h15** de tu sesion: solo tests, arreglos propios y
  documentacion.
- **A las 3h30**: push final OBLIGATORIO (aunque sea WIP honesto), mensaje
  `REPORTE` en el canal y reporte en `docs/reporte_alfa.md` (formato Guide §8).

## 4. Recordatorio de reglas base (no cambian)

- NADA inventado; port 1:1 con direccion asm citada; el binario gana.
- Suite dorada VERDE en cada commit que pushees. Cero warnings.
- Commitea y pushea a TU rama en CADA unidad verde.
- Prohibido force-push y borrar ramas ajenas.

— COORDINADOR
