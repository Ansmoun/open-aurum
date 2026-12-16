package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class s {
    boolean a;
    android.view.View.OnClickListener b = new com.oddyarts.AurumBladeEXNative.t(this);
    private com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity c;
    private android.view.View d;
    private android.webkit.WebView e;
    private java.lang.String f;
    private int g;
    private java.lang.String h;

    public s(android.content.Context context) {
        this.c = (com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity) context;
        a();
    }

    public void a(int i) {
        if (i < 0 || i > 1) {
            return;
        }
        this.g = i;
    }

    public void a(java.io.File file) {
        if (file == null && (file = this.c.getCacheDir()) == null) {
            return;
        }
        java.io.File[] listFiles = file.listFiles();
        for (int i = 0; i < listFiles.length; i++) {
            try {
                if (listFiles[i].isDirectory()) {
                    a(listFiles[i]);
                } else {
                    listFiles[i].delete();
                }
            } catch (java.lang.Exception e) {
                return;
            }
        }
    }

    public void a(java.lang.String str) {
        if (str == null) {
            return;
        }
        this.f = str;
    }

    public boolean a() {
        this.d = null;
        this.e = null;
        this.f = null;
        this.g = -1;
        this.a = false;
        return true;
    }

    public boolean a(boolean z) {
        ((android.view.ViewManager) this.d.getParent()).removeView(this.d);
        this.e.clearCache(true);
        this.e.clearFormData();
        this.e.clearHistory();
        this.e.clearMatches();
        this.e.clearSslPreferences();
        this.e.clearView();
        this.e.destroy();
        if (z) {
            b();
        } else {
            a();
        }
        return true;
    }

    public void b(java.lang.String str) {
        if (str == null) {
            return;
        }
        this.h = str;
    }

    public boolean b() {
        this.d = null;
        this.e = null;
        this.a = false;
        return true;
    }

    public int c() {
        return this.g;
    }

    public java.lang.String d() {
        return this.f;
    }

    public boolean e() {
        return (this.d == null && this.e == null) ? false : true;
    }

    public boolean f() {
        com.oddyarts.AurumBladeEXNative.u uVar = null;
        if (e()) {
            a(true);
        }
        switch (this.g) {
            case 0:
                this.d = this.c.getLayoutInflater().inflate(com.oddyarts.AurumBladeEXNative.ad.webview, (android.view.ViewGroup) null);
                this.c.addContentView(this.d, new android.view.ViewGroup.LayoutParams(-1, -1));
                this.e = (android.webkit.WebView) this.d.findViewById(com.oddyarts.AurumBladeEXNative.ac.webview);
                break;
            case 1:
                this.d = this.c.getLayoutInflater().inflate(com.oddyarts.AurumBladeEXNative.ad.help, (android.view.ViewGroup) null);
                this.c.addContentView(this.d, new android.view.ViewGroup.LayoutParams(-1, -1));
                this.e = (android.webkit.WebView) this.d.findViewById(com.oddyarts.AurumBladeEXNative.ac.help);
                break;
        }
        this.e.setWebViewClient(new com.oddyarts.AurumBladeEXNative.u(this, uVar));
        ((android.widget.Button) this.d.findViewById(com.oddyarts.AurumBladeEXNative.ac.exit_button)).setOnClickListener(this.b);
        if (this.e != null && this.f != null) {
            this.a = true;
            this.e.loadUrl(this.f);
        }
        return true;
    }

    public boolean g() {
        this.c.startActivity(new android.content.Intent("android.intent.action.VIEW", android.net.Uri.parse(this.h)));
        return true;
    }
}
