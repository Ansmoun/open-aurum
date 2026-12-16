package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class x extends android.opengl.GLSurfaceView {
    com.oddyarts.AurumBladeEXNative.w a;
    com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity b;
    int c;
    private android.content.Context d;

    public x(android.content.Context context) {
        super(context);
        this.a = null;
        this.d = null;
        this.c = 0;
        a();
        this.d = context;
        this.b = (com.oddyarts.AurumBladeEXNative.AurumBladeEXNativeActivity) this.d;
        setEGLContextClientVersion(1);
        this.a = new com.oddyarts.AurumBladeEXNative.w(this.d, this.b.a(), this.b.b());
        setRenderer(this.a);
    }

    private void a() {
        setOnTouchListener(new com.oddyarts.AurumBladeEXNative.y(this));
    }
}
