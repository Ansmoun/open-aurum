package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class a {
    public static final boolean a = true;
    public static final boolean b = false;
    static final /* synthetic */ boolean c;
    private static final byte d = 61;
    private static final byte e = 10;
    private static final byte[] f;
    private static final byte[] g;
    private static final byte[] h;
    private static final byte[] i;
    private static final byte j = -5;
    private static final byte k = -1;

    static {
        c = !com.oddyarts.AurumBladeEXNative.a.a.a.class.desiredAssertionStatus();
        f = new byte[]{65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 43, 47};
        g = new byte[]{65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 45, 95};
        h = new byte[]{-9, -9, -9, -9, -9, -9, -9, -9, -9, j, j, -9, -9, j, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, j, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, 62, -9, -9, -9, 63, 52, 53, 54, 55, 56, 57, 58, 59, 60, d, -9, -9, -9, k, -9, -9, -9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, e, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -9, -9, -9, -9, -9, -9, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -9, -9, -9, -9, -9};
        i = new byte[]{-9, -9, -9, -9, -9, -9, -9, -9, -9, j, j, -9, -9, j, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, j, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, -9, 62, -9, -9, 52, 53, 54, 55, 56, 57, 58, 59, 60, d, -9, -9, -9, k, -9, -9, -9, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, e, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, -9, -9, -9, -9, 63, -9, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, -9, -9, -9, -9, -9};
    }

    private a() {
    }

    private static int a(byte[] bArr, int i2, byte[] bArr2, int i3, byte[] bArr3) {
        if (bArr[i2 + 2] == 61) {
            bArr2[i3] = (byte) ((((bArr3[bArr[i2]] << 24) >>> 6) | ((bArr3[bArr[i2 + 1]] << 24) >>> 12)) >>> 16);
            return 1;
        }
        if (bArr[i2 + 3] == 61) {
            int i4 = ((bArr3[bArr[i2]] << 24) >>> 6) | ((bArr3[bArr[i2 + 1]] << 24) >>> 12) | ((bArr3[bArr[i2 + 2]] << 24) >>> 18);
            bArr2[i3] = (byte) (i4 >>> 16);
            bArr2[i3 + 1] = (byte) (i4 >>> 8);
            return 2;
        }
        int i5 = ((bArr3[bArr[i2]] << 24) >>> 6) | ((bArr3[bArr[i2 + 1]] << 24) >>> 12) | ((bArr3[bArr[i2 + 2]] << 24) >>> 18) | ((bArr3[bArr[i2 + 3]] << 24) >>> 24);
        bArr2[i3] = (byte) (i5 >> 16);
        bArr2[i3 + 1] = (byte) (i5 >> 8);
        bArr2[i3 + 2] = (byte) i5;
        return 3;
    }

    public static java.lang.String a(byte[] bArr) {
        return a(bArr, 0, bArr.length, f, true);
    }

    public static java.lang.String a(byte[] bArr, int i2, int i3, byte[] bArr2, boolean z) {
        byte[] a2 = a(bArr, i2, i3, bArr2, Integer.MAX_VALUE);
        int length = a2.length;
        while (!z && length > 0 && a2[length - 1] == 61) {
            length--;
        }
        return new java.lang.String(a2, 0, length);
    }

    public static java.lang.String a(byte[] bArr, boolean z) {
        return a(bArr, 0, bArr.length, g, z);
    }

    public static byte[] a(java.lang.String str) {
        byte[] bytes = str.getBytes();
        return a(bytes, 0, bytes.length);
    }

    public static byte[] a(byte[] bArr, int i2, int i3) {
        return a(bArr, i2, i3, h);
    }

    public static byte[] a(byte[] bArr, int i2, int i3, byte[] bArr2) {
        int i4;
        int i5;
        byte[] bArr3 = new byte[((i3 * 3) / 4) + 2];
        byte[] bArr4 = new byte[4];
        int i6 = 0;
        int i7 = 0;
        int i8 = 0;
        while (true) {
            if (i6 >= i3) {
                break;
            }
            byte b2 = (byte) (bArr[i6 + i2] & Byte.MAX_VALUE);
            byte b3 = bArr2[b2];
            if (b3 < -5) {
                throw new com.oddyarts.AurumBladeEXNative.a.a.b("Bad Base64 input character at " + i6 + ": " + ((int) bArr[i6 + i2]) + "(decimal)");
            }
            if (b3 < -1) {
                i4 = i7;
                i5 = i8;
            } else if (b2 == 61) {
                int i9 = i3 - i6;
                byte b4 = (byte) (bArr[(i3 - 1) + i2] & Byte.MAX_VALUE);
                if (i7 == 0 || i7 == 1) {
                    throw new com.oddyarts.AurumBladeEXNative.a.a.b("invalid padding byte '=' at byte offset " + i6);
                }
                if ((i7 == 3 && i9 > 2) || (i7 == 4 && i9 > 1)) {
                    throw new com.oddyarts.AurumBladeEXNative.a.a.b("padding byte '=' falsely signals end of encoded value at offset " + i6);
                }
                if (b4 != 61 && b4 != 10) {
                    throw new com.oddyarts.AurumBladeEXNative.a.a.b("encoded value has invalid trailing byte");
                }
            } else {
                i4 = i7 + 1;
                bArr4[i7] = b2;
                if (i4 == 4) {
                    i5 = a(bArr4, 0, bArr3, i8, bArr2) + i8;
                    i4 = 0;
                } else {
                    i5 = i8;
                }
            }
            i6++;
            i8 = i5;
            i7 = i4;
        }
        if (i7 != 0) {
            if (i7 == 1) {
                throw new com.oddyarts.AurumBladeEXNative.a.a.b("single trailing character at offset " + (i3 - 1));
            }
            int i10 = i7 + 1;
            bArr4[i7] = d;
            i8 += a(bArr4, 0, bArr3, i8, bArr2);
        }
        byte[] bArr5 = new byte[i8];
        java.lang.System.arraycopy(bArr3, 0, bArr5, 0, i8);
        return bArr5;
    }

    public static byte[] a(byte[] bArr, int i2, int i3, byte[] bArr2, int i4) {
        int i5 = ((i3 + 2) / 3) * 4;
        byte[] bArr3 = new byte[i5 + (i5 / i4)];
        int i6 = i3 - 2;
        int i7 = 0;
        int i8 = 0;
        int i9 = 0;
        while (i9 < i6) {
            int i10 = ((bArr[i9 + i2] << 24) >>> 8) | ((bArr[(i9 + 1) + i2] << 24) >>> 16) | ((bArr[(i9 + 2) + i2] << 24) >>> 24);
            bArr3[i8] = bArr2[i10 >>> 18];
            bArr3[i8 + 1] = bArr2[(i10 >>> 12) & 63];
            bArr3[i8 + 2] = bArr2[(i10 >>> 6) & 63];
            bArr3[i8 + 3] = bArr2[i10 & 63];
            int i11 = i7 + 4;
            if (i11 == i4) {
                bArr3[i8 + 4] = e;
                i8++;
                i11 = 0;
            }
            i9 += 3;
            i8 += 4;
            i7 = i11;
        }
        if (i9 < i3) {
            a(bArr, i9 + i2, i3 - i9, bArr3, i8, bArr2);
            if (i7 + 4 == i4) {
                bArr3[i8 + 4] = e;
                i8++;
            }
            i8 += 4;
        }
        if (c || i8 == bArr3.length) {
            return bArr3;
        }
        throw new java.lang.AssertionError();
    }

    /* JADX WARN: Can't fix incorrect switch cases order, some code will duplicate */
    /* JADX WARN: Code restructure failed: missing block: B:12:0x0027, code lost:
    
        return r7;
     */
    /*
        Code decompiled incorrectly, please refer to instructions dump.
        To view partially-correct add '--show-bad-code' argument
    */
    private static byte[] a(byte[] r4, int r5, int r6, byte[] r7, int r8, byte[] r9) {
        /*
            r3 = 61
            r0 = 0
            if (r6 <= 0) goto L28
            r1 = r4[r5]
            int r1 = r1 << 24
            int r1 = r1 >>> 8
            r2 = r1
        Lc:
            r1 = 1
            if (r6 <= r1) goto L2a
            int r1 = r5 + 1
            r1 = r4[r1]
            int r1 = r1 << 24
            int r1 = r1 >>> 16
        L17:
            r1 = r1 | r2
            r2 = 2
            if (r6 <= r2) goto L23
            int r0 = r5 + 2
            r0 = r4[r0]
            int r0 = r0 << 24
            int r0 = r0 >>> 24
        L23:
            r0 = r0 | r1
            switch(r6) {
                case 1: goto L6e;
                case 2: goto L4f;
                case 3: goto L2c;
                default: goto L27;
            }
        L27:
            return r7
        L28:
            r2 = r0
            goto Lc
        L2a:
            r1 = r0
            goto L17
        L2c:
            int r1 = r0 >>> 18
            r1 = r9[r1]
            r7[r8] = r1
            int r1 = r8 + 1
            int r2 = r0 >>> 12
            r2 = r2 & 63
            r2 = r9[r2]
            r7[r1] = r2
            int r1 = r8 + 2
            int r2 = r0 >>> 6
            r2 = r2 & 63
            r2 = r9[r2]
            r7[r1] = r2
            int r1 = r8 + 3
            r0 = r0 & 63
            r0 = r9[r0]
            r7[r1] = r0
            goto L27
        L4f:
            int r1 = r0 >>> 18
            r1 = r9[r1]
            r7[r8] = r1
            int r1 = r8 + 1
            int r2 = r0 >>> 12
            r2 = r2 & 63
            r2 = r9[r2]
            r7[r1] = r2
            int r1 = r8 + 2
            int r0 = r0 >>> 6
            r0 = r0 & 63
            r0 = r9[r0]
            r7[r1] = r0
            int r0 = r8 + 3
            r7[r0] = r3
            goto L27
        L6e:
            int r1 = r0 >>> 18
            r1 = r9[r1]
            r7[r8] = r1
            int r1 = r8 + 1
            int r0 = r0 >>> 12
            r0 = r0 & 63
            r0 = r9[r0]
            r7[r1] = r0
            int r0 = r8 + 2
            r7[r0] = r3
            int r0 = r8 + 3
            r7[r0] = r3
            goto L27
        */
        throw new UnsupportedOperationException("Method not decompiled: com.oddyarts.AurumBladeEXNative.a.a.a.a(byte[], int, int, byte[], int, byte[]):byte[]");
    }

    public static byte[] b(java.lang.String str) {
        byte[] bytes = str.getBytes();
        return b(bytes, 0, bytes.length);
    }

    public static byte[] b(byte[] bArr) {
        return a(bArr, 0, bArr.length);
    }

    public static byte[] b(byte[] bArr, int i2, int i3) {
        return a(bArr, i2, i3, i);
    }

    public static byte[] c(byte[] bArr) {
        return b(bArr, 0, bArr.length);
    }
}
