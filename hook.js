console.log("[*] Hook cargado");

// Listar módulos
var mods = Process.enumerateModules();
for (var i = 0; i < mods.length; i++) {
    var n = mods[i].name;
    if (n.indexOf("GameNDK") !== -1 || n.indexOf("Native") !== -1 || n.indexOf("frida") !== -1) {
        console.log("[MOD] " + n + " @ " + mods[i].base);
    }
}

// Buscar el módulo del juego
var lib = Process.findModuleByName("libGameNDKLIB.so");
if (lib) {
    console.log("[+] Módulo del juego: " + lib.name + " @ " + lib.base);

    // Hook 1: loadMap
    try {
        var loadMapAddr = lib.base.add(0x25b6c);
        Interceptor.attach(loadMapAddr, {
            onEnter: function(args) {
                console.log("[LOADMAP] a1=" + args[0].toInt32() + " a2=" + args[1].toInt32() + " a3=" + args[2].toInt32());
            }
        });
        console.log("[*] loadMap hook OK");
    } catch(e) {
        console.log("[-] Error loadMap: " + e.message);
    }

    // Hook 2: sprintf (filtrado, solo rutas de mapas)
    var sprintf = Module.findExportByName("libc.so", "sprintf");
    if (sprintf) {
        Interceptor.attach(sprintf, {
            onEnter: function(args) {
                var fmt = args[1].readCString();
                if (fmt && (fmt.indexOf("res/mapData/mapData_%d.dat") !== -1 || fmt.indexOf("res/resultimage/resultimage_%d.png") !== -1)) {
                    console.log("[SPRINTF] " + fmt + " id=" + args[2].toInt32());
                }
            }
        });
        console.log("[*] sprintf hook OK");
    }
} else {
    console.log("[-] libGameNDKLIB.so no encontrado.");
}
