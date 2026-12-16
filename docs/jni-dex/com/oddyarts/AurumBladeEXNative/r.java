package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class r {
    private android.content.Context a;
    private android.media.SoundPool b = new android.media.SoundPool(10, 3, 0);

    public r(android.content.Context context) {
        this.a = null;
        this.a = context;
    }

    public int a(int i) {
        try {
            android.content.res.AssetFileDescriptor openFd = this.a.getResources().getAssets().openFd("res/sound/" + i + ".mp3");
            int load = this.b.load(openFd.getFileDescriptor(), openFd.getStartOffset(), openFd.getLength(), 1);
            openFd.close();
            return load;
        } catch (java.lang.Exception e) {
            android.util.Log.e("loadEffectSoundResource()", "Exception : " + e);
            return -1;
        }
    }

    public boolean b(int i) {
        if (i < 0) {
            return false;
        }
        try {
            return this.b.play(i, 1.0f, 1.0f, 1, 0, 1.0f) != 0;
        } catch (java.lang.Exception e) {
            android.util.Log.e("playEffectSound()", "Exception : " + e);
            return false;
        }
    }

    public boolean c(int i) {
        if (i < 0) {
            return false;
        }
        try {
            this.b.stop(i);
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("stopEffectSound()", "Exception : " + e);
            return false;
        }
    }
}
