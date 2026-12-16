package com.oddyarts.AurumBladeEXNative;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class q {
    java.net.Socket a;
    java.io.BufferedInputStream b = null;
    java.io.BufferedOutputStream c = null;
    java.io.DataInputStream d = null;
    java.io.DataOutputStream e = null;

    public q() {
        this.a = null;
        this.a = null;
    }

    int a(byte[] bArr, int i) {
        return ((bArr[i + 0] & 255) << 24) | ((bArr[i + 1] & 255) << 16) | ((bArr[i + 2] & 255) << 8) | (bArr[i + 3] & 255);
    }

    void a(int i, byte[] bArr, int i2) {
        bArr[i2 + 0] = (byte) ((i >> 24) & android.support.v4.view.ag.b);
        bArr[i2 + 1] = (byte) ((i >> 16) & android.support.v4.view.ag.b);
        bArr[i2 + 2] = (byte) ((i >> 8) & android.support.v4.view.ag.b);
        bArr[i2 + 3] = (byte) (i & android.support.v4.view.ag.b);
    }

    void a(short s, byte[] bArr, int i) {
        bArr[i + 0] = (byte) ((s >> 8) & android.support.v4.view.ag.b);
        bArr[i + 1] = (byte) (s & 255);
    }

    public boolean a() {
        try {
            java.net.InetSocketAddress inetSocketAddress = new java.net.InetSocketAddress(com.oddyarts.AurumBladeEXNative.o.m, com.oddyarts.AurumBladeEXNative.o.n);
            this.a = new java.net.Socket();
            this.a.connect(inetSocketAddress, 2000);
            this.b = new java.io.BufferedInputStream(this.a.getInputStream());
            this.c = new java.io.BufferedOutputStream(this.a.getOutputStream(), 1024);
            this.d = new java.io.DataInputStream(this.b);
            this.e = new java.io.DataOutputStream(this.c);
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("createSocket()", "Exception : " + e);
            c();
            return false;
        }
    }

    public boolean a(byte[] bArr) {
        try {
            this.e.write(bArr, 0, 1024);
            this.e.flush();
            return true;
        } catch (java.lang.Exception e) {
            android.util.Log.e("writeNetData()", "Exception : " + e);
            c();
            return false;
        }
    }

    short b(byte[] bArr, int i) {
        return (short) (((bArr[i + 0] & 255) << 8) | (bArr[i + 1] & 255));
    }

    public byte[] b() {
        int i = 0;
        byte[] bArr = new byte[1024];
        byte[] bArr2 = new byte[1024];
        do {
            try {
                int read = this.d.read(bArr, 0, 1024);
                if (read < 0) {
                    c();
                    return null;
                }
                java.lang.System.arraycopy(bArr, 0, bArr2, i, read);
                i += read;
            } catch (java.lang.Exception e) {
                android.util.Log.e("readNetData()", "Exception(대기) : " + e);
                return null;
            }
        } while (i < 1024);
        return bArr2;
    }

    public void c() {
        try {
            if (this.e != null) {
                this.e.close();
                this.e = null;
            }
            if (this.d != null) {
                this.d.close();
                this.d = null;
            }
            if (this.c != null) {
                this.c.close();
                this.c = null;
            }
            if (this.b != null) {
                this.b.close();
                this.b = null;
            }
            if (this.a != null) {
                this.a.close();
                this.a = null;
            }
        } catch (java.lang.Exception e) {
            android.util.Log.e("clearSocket()", "Exception : " + e);
        }
    }
}
