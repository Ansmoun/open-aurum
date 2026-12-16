package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class p {
    private android.content.Context b;
    private int c = 0;
    public android.media.MediaPlayer a = null;

    public p(android.content.Context context) {
        this.b = null;
        this.b = context;
        a(0);
    }

    public int a() {
        return this.c;
    }

    public void a(int i) {
        this.c = i;
    }

    public boolean a(boolean z) {
        if (this.a == null) {
            return false;
        }
        try {
            this.a.setLooping(z);
            this.a.start();
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("playAVSound()", "Exception : " + e);
            return false;
        }
    }

    public boolean b() {
        if (this.a == null) {
            return false;
        }
        try {
            this.a.release();
            this.a = null;
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("releaseAVSoundResource()", "Exception : " + e);
            return false;
        }
    }

    public boolean b(int i) {
        if (this.a != null) {
            return false;
        }
        try {
            this.a = new android.media.MediaPlayer();
            android.content.res.AssetFileDescriptor openFd = this.b.getResources().getAssets().openFd("res/sound/" + i + ".mp3");
            this.a.setDataSource(openFd.getFileDescriptor(), openFd.getStartOffset(), openFd.getLength());
            this.a.prepare();
            openFd.close();
            a(i);
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("loadAVSoundResource()", "Exception : " + e);
            return false;
        }
    }

    public boolean c() {
        if (this.a == null) {
            return false;
        }
        return this.a.isPlaying();
    }

    public boolean d() {
        if (this.a == null) {
            return false;
        }
        try {
            this.a.stop();
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("stopAVSound()", "Exception : " + e);
            return false;
        }
    }
}
