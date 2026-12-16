package com.oddyarts.AurumBladeEXNative.a.a;

/* loaded from: /workspace/github__Ansmoun__open-aurum/extracted/classes.dex */
public class s {
    private static final java.lang.String a = "IABUtil/Security";
    private static final java.lang.String b = "RSA";
    private static final java.lang.String c = "SHA1withRSA";

    public static java.security.PublicKey a(java.lang.String str) {
        try {
            return java.security.KeyFactory.getInstance(b).generatePublic(new java.security.spec.X509EncodedKeySpec(com.oddyarts.AurumBladeEXNative.a.a.a.a(str)));
        } catch (com.oddyarts.AurumBladeEXNative.a.a.b e) {
            android.util.Log.e(a, "Base64 decoding failed.");
            throw new java.lang.IllegalArgumentException(e);
        } catch (java.security.NoSuchAlgorithmException e2) {
            throw new java.lang.RuntimeException(e2);
        } catch (java.security.spec.InvalidKeySpecException e3) {
            android.util.Log.e(a, "Invalid key specification.");
            throw new java.lang.IllegalArgumentException(e3);
        }
    }

    public static boolean a(java.lang.String str, java.lang.String str2, java.lang.String str3) {
        if (!android.text.TextUtils.isEmpty(str2) && !android.text.TextUtils.isEmpty(str) && !android.text.TextUtils.isEmpty(str3)) {
            return a(a(str), str2, str3);
        }
        android.util.Log.e(a, "Purchase verification failed: missing data.");
        return false;
    }

    public static boolean a(java.security.PublicKey publicKey, java.lang.String str, java.lang.String str2) {
        try {
            java.security.Signature signature = java.security.Signature.getInstance(c);
            signature.initVerify(publicKey);
            signature.update(str.getBytes());
            if (signature.verify(com.oddyarts.AurumBladeEXNative.a.a.a.a(str2))) {
                return true;
            }
            android.util.Log.e(a, "Signature verification failed.");
            return false;
        } catch (com.oddyarts.AurumBladeEXNative.a.a.b e) {
            android.util.Log.e(a, "Base64 decoding failed.");
            return false;
        } catch (java.security.InvalidKeyException e2) {
            android.util.Log.e(a, "Invalid key specification.");
            return false;
        } catch (java.security.NoSuchAlgorithmException e3) {
            android.util.Log.e(a, "NoSuchAlgorithmException.");
            return false;
        } catch (java.security.SignatureException e4) {
            android.util.Log.e(a, "Signature exception.");
            return false;
        }
    }
}
