import frida, sys, time
def on_message(message, data):
    if message['type'] == 'send':
        print(f"[FRIDA] {message['payload']}")
    elif message['type'] == 'error':
        print(f"[ERROR] {message['stack']}")

try:
    device = frida.get_device_manager().add_remote_device("127.0.0.1:27042")
    session = device.attach("Gadget")
    print("[*] Sesión Frida establecida.")
    
    script_code = """
    console.log("[*] Hook cargado en el proceso.");
    var lib = Process.getModuleByName("libGameNDKLIB.so");
    if (lib) {
        var loadMap = lib.base.add(0x25b6c);
        Interceptor.attach(loadMap, {
            onEnter: function (args) {
                send("[!] loadMap ID=" + args[0].toInt32() + " X=" + args[1].toInt32() + " Y=" + args[2].toInt32());
            }
        });
        send("[*] Hook en loadMap instalado con éxito.");
    } else {
        send("[-] No se encontró libGameNDKLIB.so");
    }
    """
    script = session.create_script(script_code)
    script.on('message', on_message)
    script.load()
    
    # Opcional: resume() si el proceso está pausado, aunque objection suele hacerlo
    # device.resume(session.pid) 
    
    print("[*] Esperando 10 segundos para capturar eventos (cambia de sala en el juego)...")
    time.sleep(10)
    print("[*] Cerrando sesión.")
    session.detach()
except Exception as e:
    print(f"[-] Error conectando a Frida: {e}")
