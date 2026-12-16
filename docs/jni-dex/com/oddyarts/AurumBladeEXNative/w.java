package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class w implements android.opengl.GLSurfaceView.Renderer {
    public com.oddyarts.AurumBladeEXNative.Natives a;
    private android.content.Context b;
    private long c;
    private long d;

    public w(android.content.Context context, int i, int i2) {
        this.a = null;
        this.b = null;
        this.b = context;
        this.a = new com.oddyarts.AurumBladeEXNative.Natives(this.b, i, i2);
    }

    private boolean a(javax.microedition.khronos.opengles.GL10 gl10) {
        return a(gl10, "GL_OES_framebuffer_object");
    }

    private boolean a(javax.microedition.khronos.opengles.GL10 gl10, java.lang.String str) {
        return new java.lang.StringBuilder(" ").append(gl10.glGetString(7939)).append(" ").toString().indexOf(new java.lang.StringBuilder(" ").append(str).append(" ").toString()) >= 0;
    }

    public void a() {
    }

    public void a(int i) {
        this.a.ndkKeyPress(i);
    }

    public void a(int i, int i2, int i3) {
        this.a.ndkTouchPress(i, i2, i3);
    }

    public void b(int i) {
        this.a.ndkKeyRelease(i);
    }

    public void b(int i, int i2, int i3) {
        this.a.ndkTouchRelease(i, i2, i3);
    }

    public void c(int i) {
        this.a.ndkKeyRepeat(i);
    }

    public void c(int i, int i2, int i3) {
        this.a.ndkTouchDrag(i, i2, i3);
    }

    @Override // android.opengl.GLSurfaceView.Renderer
    public void onDrawFrame(javax.microedition.khronos.opengles.GL10 gl10) {
        this.c = java.lang.System.currentTimeMillis();
        this.a.ndkOpenGLDraw();
        this.c = java.lang.System.currentTimeMillis() - this.c;
        if (this.c < 50) {
            try {
                this.d = 50 - this.c;
                java.lang.Thread.sleep(this.d);
            } catch (java.lang.Exception e) {
                java.lang.System.out.println("onDrawFrame() - Exception " + e);
            }
        }
    }

    @Override // android.opengl.GLSurfaceView.Renderer
    public void onSurfaceChanged(javax.microedition.khronos.opengles.GL10 gl10, int i, int i2) {
        this.a.ndkSurfaceChanged(i, i2);
    }

    @Override // android.opengl.GLSurfaceView.Renderer
    public void onSurfaceCreated(javax.microedition.khronos.opengles.GL10 gl10, javax.microedition.khronos.egl.EGLConfig eGLConfig) {
        try {
            this.a.ndkOpenGLInit(this.b.getPackageManager().getApplicationInfo("com.oddyarts.AurumBladeEXNative", 0).sourceDir, a(gl10));
        } catch (android.content.pm.PackageManager.NameNotFoundException e) {
            e.printStackTrace();
            throw new java.lang.RuntimeException("Unable to locate assets, aborting...");
        }
    }
}
