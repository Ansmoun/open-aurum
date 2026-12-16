package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class AurumBladeEXNativeActivity extends android.app.Activity {
    static final java.lang.String a = "IN_APP_V3";
    static final int b = 10001;
    static final int c = 20001;
    static final java.lang.String g = "AurumBlade";
    private static com.oddyarts.AurumBladeEXNative.s k = null;
    private com.oddyarts.AurumBladeEXNative.a.a.d p;
    private android.view.Display i = null;
    private com.oddyarts.AurumBladeEXNative.x j = null;
    private com.oddyarts.AurumBladeEXNative.m l = null;
    private boolean m = false;
    private int n = 0;
    private int o = 0;
    private boolean q = false;
    com.oddyarts.AurumBladeEXNative.a.a.o d = new com.oddyarts.AurumBladeEXNative.e(this);
    com.oddyarts.AurumBladeEXNative.a.a.m e = new com.oddyarts.AurumBladeEXNative.f(this);
    com.oddyarts.AurumBladeEXNative.a.a.k f = new com.oddyarts.AurumBladeEXNative.g(this);
    private java.lang.String r = null;
    boolean h = false;

    /* JADX WARN: Removed duplicated region for block: B:11:0x0028  */
    /* JADX WARN: Removed duplicated region for block: B:27:? A[RETURN, SYNTHETIC] */
    /*
        Code decompiled incorrectly, please refer to instructions dump.
        To view partially-correct add '--show-bad-code' argument
    */
    private android.graphics.Point a(android.view.Display r10) {
        /*
            r9 = this;
            r0 = 1
            r3 = 0
            r2 = 0
            java.lang.Class<android.view.Display> r1 = android.view.Display.class
            java.lang.String r4 = "getSize"
            r5 = 1
            java.lang.Class[] r5 = new java.lang.Class[r5]     // Catch: java.lang.Exception -> L67
            r6 = 0
            java.lang.Class<android.graphics.Point> r7 = android.graphics.Point.class
            r5[r6] = r7     // Catch: java.lang.Exception -> L67
            java.lang.reflect.Method r4 = r1.getMethod(r4, r5)     // Catch: java.lang.Exception -> L67
            if (r4 == 0) goto L99
            android.graphics.Point r1 = new android.graphics.Point     // Catch: java.lang.Exception -> L67
            r1.<init>()     // Catch: java.lang.Exception -> L67
            r2 = 1
            java.lang.Object[] r2 = new java.lang.Object[r2]     // Catch: java.lang.Exception -> L97
            r5 = 0
            r2[r5] = r1     // Catch: java.lang.Exception -> L97
            r4.invoke(r10, r2)     // Catch: java.lang.Exception -> L97
            r8 = r0
            r0 = r1
            r1 = r8
        L26:
            if (r1 != 0) goto L66
            android.graphics.Point r1 = new android.graphics.Point
            r1.<init>()
            java.lang.Class<android.view.Display> r0 = android.view.Display.class
            java.lang.String r2 = "getWidth"
            r3 = 0
            java.lang.Class[] r3 = new java.lang.Class[r3]     // Catch: java.lang.Exception -> L80
            java.lang.reflect.Method r0 = r0.getMethod(r2, r3)     // Catch: java.lang.Exception -> L80
            if (r0 == 0) goto L49
            r2 = 0
            java.lang.Object[] r2 = new java.lang.Object[r2]     // Catch: java.lang.Exception -> L80
            java.lang.Object r0 = r0.invoke(r10, r2)     // Catch: java.lang.Exception -> L80
            java.lang.Integer r0 = (java.lang.Integer) r0     // Catch: java.lang.Exception -> L80
            int r0 = r0.intValue()     // Catch: java.lang.Exception -> L80
            r1.x = r0     // Catch: java.lang.Exception -> L80
        L49:
            java.lang.Class<android.view.Display> r0 = android.view.Display.class
            java.lang.String r2 = "getHeight"
            r3 = 0
            java.lang.Class[] r3 = new java.lang.Class[r3]     // Catch: java.lang.Exception -> L80
            java.lang.reflect.Method r0 = r0.getMethod(r2, r3)     // Catch: java.lang.Exception -> L80
            if (r0 == 0) goto L95
            r2 = 0
            java.lang.Object[] r2 = new java.lang.Object[r2]     // Catch: java.lang.Exception -> L80
            java.lang.Object r0 = r0.invoke(r10, r2)     // Catch: java.lang.Exception -> L80
            java.lang.Integer r0 = (java.lang.Integer) r0     // Catch: java.lang.Exception -> L80
            int r0 = r0.intValue()     // Catch: java.lang.Exception -> L80
            r1.y = r0     // Catch: java.lang.Exception -> L80
            r0 = r1
        L66:
            return r0
        L67:
            r0 = move-exception
            r1 = r2
        L69:
            java.io.PrintStream r2 = java.lang.System.out
            java.lang.StringBuilder r4 = new java.lang.StringBuilder
            java.lang.String r5 = "getScreenSize()-1 - Exception : "
            r4.<init>(r5)
            java.lang.StringBuilder r0 = r4.append(r0)
            java.lang.String r0 = r0.toString()
            r2.println(r0)
            r0 = r1
            r1 = r3
            goto L26
        L80:
            r0 = move-exception
            java.io.PrintStream r2 = java.lang.System.out
            java.lang.StringBuilder r3 = new java.lang.StringBuilder
            java.lang.String r4 = "getScreenSize()-2 - Exception : "
            r3.<init>(r4)
            java.lang.StringBuilder r0 = r3.append(r0)
            java.lang.String r0 = r0.toString()
            r2.println(r0)
        L95:
            r0 = r1
            goto L66
        L97:
            r0 = move-exception
            goto L69
        L99:
            r1 = r3
            r0 = r2
            goto L26
        */
        throw new UnsupportedOperationException("Method not decompiled: com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity.a(android.view.Display):android.graphics.Point");
    }

    private void j() {
        android.app.AlertDialog.Builder builder = new android.app.AlertDialog.Builder(this);
        java.lang.String d = d("EXIT_GAME");
        java.lang.String d2 = d("POPUP_YES");
        java.lang.String d3 = d("POPUP_NO");
        builder.setTitle(d);
        builder.setPositiveButton(d2, new com.oddyarts.AurumBladeEXNative.j(this));
        builder.setNegativeButton(d3, new com.oddyarts.AurumBladeEXNative.k(this));
        builder.create().show();
    }

    public int a() {
        return this.n;
    }

    public void a(int i, java.lang.String str) {
        k.a(i);
        k.a(str);
    }

    public void a(java.lang.String str) {
        if (!this.q) {
            b(com.oddyarts.AurumBladeEXNative.a.a.d.a(3));
        } else {
            android.util.Log.d(g, "Launching purchase flow for gas.");
            this.p.a(this, str, b, this.e, "");
        }
    }

    public boolean a(int i) {
        this.l.sendEmptyMessage(i);
        return true;
    }

    boolean a(com.oddyarts.AurumBladeEXNative.a.a.r rVar) {
        rVar.g();
        return true;
    }

    public int b() {
        return this.o;
    }

    void b(java.lang.String str) {
        android.util.Log.e(g, "**** AurumBlade Error: " + str);
        c("Error: " + str);
    }

    public int c() {
        java.lang.String locale = getResources().getConfiguration().locale.toString();
        if (locale.equals("ko_KR") || locale.equals("ko")) {
            return 1;
        }
        return (locale.equals("ja_JP") || locale.equals("ja")) ? 2 : 0;
    }

    void c(java.lang.String str) {
        android.app.AlertDialog.Builder builder = new android.app.AlertDialog.Builder(this);
        builder.setMessage(str);
        builder.setNeutralButton("OK", (android.content.DialogInterface.OnClickListener) null);
        android.util.Log.d(g, "Showing alert dialog: " + str);
        builder.create().show();
    }

    java.lang.String d(java.lang.String str) {
        try {
            int identifier = getResources().getIdentifier(str, "string", getPackageName());
            return identifier == 0 ? str : getResources().getString(identifier);
        } catch (java.lang.Exception e) {
            java.lang.System.out.println("getStringFromXMLFile(), Exception : " + e);
            return null;
        }
    }

    public boolean d() {
        java.lang.String[] strArr = {"cn.mc1.sq", "cn.mc.sq", "cn.maocai.gamekiller", "cn.luomao.gamekiller", "org.aqua.gg", "idv.aqua.bulldog", "com.cih.game_cih", "com.cih.gamecih2", "com.cih.gamecih", "com.google.android.xyz", "com.google.android.kkk", "com.android.xxx"};
        for (android.app.ActivityManager.RunningAppProcessInfo runningAppProcessInfo : ((android.app.ActivityManager) getSystemService("activity")).getRunningAppProcesses()) {
            for (java.lang.String str : strArr) {
                if (runningAppProcessInfo.processName.equals(str)) {
                    return true;
                }
            }
        }
        return false;
    }

    public java.lang.String e() {
        return this.r;
    }

    public void e(java.lang.String str) {
        this.r = str;
    }

    public void f() {
        android.app.AlertDialog.Builder builder = new android.app.AlertDialog.Builder(this);
        java.lang.String e = e();
        if (e == null) {
            return;
        }
        builder.setTitle(e);
        builder.setNeutralButton("OK", new com.oddyarts.AurumBladeEXNative.i(this));
        builder.create().show();
    }

    public void f(java.lang.String str) {
    }

    public void g() {
        java.lang.String str;
        java.lang.String str2;
        android.app.AlertDialog.Builder builder = new android.app.AlertDialog.Builder(this);
        switch (c()) {
            case 1:
                str = "치트 관련 앱이 발견되어 게임을 종료합니다!!!";
                str2 = "확인";
                break;
            case 2:
                str = "치트 관련 앱이 발견되어 게임을 종료합니다!!!";
                str2 = "확인";
                break;
            default:
                str = "치트 관련 앱이 발견되어 게임을 종료합니다!!!";
                str2 = "확인";
                break;
        }
        builder.setTitle(str);
        builder.setNeutralButton(str2, new com.oddyarts.AurumBladeEXNative.l(this));
        builder.create().show();
    }

    public void g(java.lang.String str) {
        k.b(str);
    }

    public boolean h() {
        return k.e();
    }

    @Override // android.app.Activity
    public void onActivityResult(int i, int i2, android.content.Intent intent) {
        if (i == b && this.p.a(i, i2, intent)) {
            android.util.Log.d(a, "onActivityResult handled by IABUtil.");
        } else {
            super.onActivityResult(i, i2, intent);
        }
    }

    @Override // android.app.Activity
    public void onCreate(android.os.Bundle bundle) {
        super.onCreate(bundle);
        requestWindowFeature(1);
        getWindow().setFlags(1024, 1024);
        this.i = ((android.view.WindowManager) getSystemService("window")).getDefaultDisplay();
        android.graphics.Point a2 = a(this.i);
        this.n = a2.x;
        this.o = a2.y;
        k = new com.oddyarts.AurumBladeEXNative.s(this);
        this.j = new com.oddyarts.AurumBladeEXNative.x(this);
        setContentView(this.j);
        this.i = null;
        this.l = new com.oddyarts.AurumBladeEXNative.m(this);
        com.oddyarts.AurumBladeEXNative.a.a(this, d("GAME_RATE_PLEASE"), d("GAME_RATE_NOW"), d("GAME_RATE_LATER"), d("GAME_RATE_DONT_SHOW"));
        this.p = new com.oddyarts.AurumBladeEXNative.a.a.d(this, "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA0uzZNQU5/eweSHsnSSJBlS3DnSFiJhTd7DHgJo7CXv0+m19RSHJJsXVMU/2xnO7ctUx6+QQoVQaeA7wMkK0f82NPO0s5MGFgmkbTawgmJyyygl8J4/ri4X9L8LnB7Nd7FeVDMPy+CyiCtMqDYXYwJsQM4RL9vUzMssgaRhno8YECJJxyZT2K1WSWrXrR056wnKHzN4HZKI8cRH8R+JEPDA9/RFV9ACZxIosE+Q2auZ0VXINW4Tak7OzcpWl8y8R+1puPAEZcyGvRmRM+JlzOT/J0MW7AL+zlPsIOw2qniaCF4vf+vYWoH4WNvple2qIKa2JWWynGwdvCp4MgC1vfwwIDAQAB");
        this.p.a(false);
        this.p.a(new com.oddyarts.AurumBladeEXNative.h(this));
    }

    @Override // android.app.Activity
    public void onDestroy() {
        super.onDestroy();
        if (h()) {
            k.a(false);
        }
        k.a((java.io.File) null);
        this.j.a.a.exitGame();
        if (this.p != null) {
            this.p.a();
        }
        this.p = null;
    }

    @Override // android.app.Activity, android.view.KeyEvent.Callback
    public boolean onKeyUp(int i, android.view.KeyEvent keyEvent) {
        switch (keyEvent.getAction()) {
            case 1:
                switch (i) {
                    case 4:
                        j();
                        return true;
                }
        }
        return super.onKeyUp(i, keyEvent);
    }

    @Override // android.app.Activity
    public void onPause() {
        super.onPause();
        com.oddyarts.AurumBladeEXNative.Natives.pauseGame();
    }

    @Override // android.app.Activity
    public void onRestart() {
        super.onRestart();
    }

    @Override // android.app.Activity
    public void onResume() {
        super.onResume();
        if (this.m) {
            return;
        }
        com.oddyarts.AurumBladeEXNative.Natives.resumeGame();
    }

    @Override // android.app.Activity
    public void onStart() {
        super.onStart();
    }

    @Override // android.app.Activity
    public void onStop() {
        super.onStop();
    }

    @Override // android.app.Activity, android.view.Window.Callback
    public void onWindowFocusChanged(boolean z) {
        super.onWindowFocusChanged(z);
        if (!z) {
            this.m = true;
        } else if (this.m) {
            this.m = false;
            com.oddyarts.AurumBladeEXNative.Natives.resumeGame();
        }
    }
}
