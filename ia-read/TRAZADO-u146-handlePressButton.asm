03477c f0b5       push   {r4, r5, r6, r7, lr}
03477e be4e       ldr    r6, [pc, #0x2f8]    ; @034a78 = 0x4572c
034780 be4b       ldr    r3, [pc, #0x2f8]    ; @034a7c = 0xfffff440
034782 adb0       sub    sp, #0xb4
034784 7e44       add    r6, pc
034786 0790       str    r0, [sp, #0x1c]
034788 f258       ldr    r2, [r6, r3]
03478a 1368       ldr    r3, [r2]
03478c 2b93       str    r3, [sp, #0xac]
03478e bc4b       ldr    r3, [pc, #0x2f0]    ; @034a80 = 0xfffff770
034790 f558       ldr    r5, [r6, r3]
034792 0892       str    r2, [sp, #0x20]
034794 2b68       ldr    r3, [r5]
034796 1f1e       subs   r7, r3, #0
034798 00d0       beq    #0x3479c
03479a 1f88       ldrh   r7, [r3]
03479c 079c       ldr    r4, [sp, #0x1c]
03479e 122c       cmp    r4, #0x12
0347a0 01d9       bls    #0x347a6
0347a2 00f02efc   bl     #0x35002
0347a6 201c       adds   r0, r4, #0
0347a8 3af0fcf8   bl     #0x6e9a4
; ---- tabla @0347ac ----
13008b00b000ee0013024202730282028c022b042b042b042b048203a603cf0310042b044203
0347d2 002b       cmp    r3, #0
0347d4 01d1       bne    #0x347da
0347d6 00f049fc   bl     #0x3506c
0347da 0121       movs   r1, #1
0347dc 181c       adds   r0, r3, #0
0347de 4942       rsbs   r1, r1, #0
0347e0 f7f752f8   bl     #0x2b888
0347e4 0028       cmp    r0, #0
0347e6 01d1       bne    #0x347ec
0347e8 00f040fc   bl     #0x3506c
0347ec 2868       ldr    r0, [r5]
0347ee 2ff0e9f8   bl     #0x639c4
0347f2 2b68       ldr    r3, [r5]
0347f4 0590       str    r0, [sp, #0x14]
0347f6 0027       movs   r7, #0
0347f8 d85f       ldrsh  r0, [r3, r7]
0347fa 2ff04bf8   bl     #0x63894
0347fe 0028       cmp    r0, #0
034800 4ed1       bne    #0x348a0
034802 a04b       ldr    r3, [pc, #0x280]    ; @034a84 = 0xfffff70c
034804 9f22       movs   r2, #0x9f
034806 5200       lsls   r2, r2, #1
034808 f158       ldr    r1, [r6, r3]
03480a 8b5e       ldrsh  r3, [r1, r2]
03480c 0691       str    r1, [sp, #0x18]
03480e 002b       cmp    r3, #0
034810 46db       blt    #0x348a0
034812 9d4a       ldr    r2, [pc, #0x274]    ; @034a88 = 0xfffff5f0
034814 b758       ldr    r7, [r6, r2]
034816 0022       movs   r2, #0
034818 ba56       ldrsb  r2, [r7, r2]
03481a 002a       cmp    r2, #0
03481c 01d0       beq    #0x34822
03481e 00f0f4fb   bl     #0x3500a
034822 9a4a       ldr    r2, [pc, #0x268]    ; @034a8c = 0xfffff738
034824 b258       ldr    r2, [r6, r2]
034826 4232       adds   r2, #0x42
034828 1278       ldrb   r2, [r2]
03482a 1206       lsls   r2, r2, #0x18
03482c 1216       asrs   r2, r2, #0x18
03482e 002a       cmp    r2, #0
034830 01dc       bgt    #0x34836
034832 00f0eafb   bl     #0x3500a
034836 964a       ldr    r2, [pc, #0x258]    ; @034a90 = 0xfffff42c
034838 b458       ldr    r4, [r6, r2]
03483a da00       lsls   r2, r3, #3
03483c d318       adds   r3, r2, r3
03483e 1857       ldrsb  r0, [r3, r4]
034840 2ff03ef8   bl     #0x638c0
034844 0028       cmp    r0, #0
034846 01d0       beq    #0x3484c
034848 00f0dffb   bl     #0x3500a
03484c 2b68       ldr    r3, [r5]
03484e 0021       movs   r1, #0
034850 5b5e       ldrsh  r3, [r3, r1]
034852 da00       lsls   r2, r3, #3
034854 d318       adds   r3, r2, r3
034856 e35c       ldrb   r3, [r4, r3]
034858 032b       cmp    r3, #3
03485a 21d8       bhi    #0x348a0
03485c 00f0ddfb   bl     #0x3501a
034860 8a4b       ldr    r3, [pc, #0x228]    ; @034a8c = 0xfffff738
034862 f358       ldr    r3, [r6, r3]
034864 4433       adds   r3, #0x44
034866 1b78       ldrb   r3, [r3]
034868 1b06       lsls   r3, r3, #0x18
03486a 1b16       asrs   r3, r3, #0x18
03486c 002b       cmp    r3, #0
03486e 17dd       ble    #0x348a0
034870 874b       ldr    r3, [pc, #0x21c]    ; @034a90 = 0xfffff42c
034872 069f       ldr    r7, [sp, #0x18]
034874 9f20       movs   r0, #0x9f
034876 4000       lsls   r0, r0, #1
034878 f458       ldr    r4, [r6, r3]
03487a 3b5e       ldrsh  r3, [r7, r0]
03487c da00       lsls   r2, r3, #3
03487e d318       adds   r3, r2, r3
034880 1857       ldrsb  r0, [r3, r4]
034882 2ff01df8   bl     #0x638c0
034886 0128       cmp    r0, #1
034888 0ad1       bne    #0x348a0
03488a 2b68       ldr    r3, [r5]
03488c 0020       movs   r0, #0
03488e 1b5e       ldrsh  r3, [r3, r0]
034890 da00       lsls   r2, r3, #3
034892 d318       adds   r3, r2, r3
034894 1b5d       ldrb   r3, [r3, r4]
034896 043b       subs   r3, #4
034898 022b       cmp    r3, #2
03489a 01d8       bhi    #0x348a0
03489c 00f0bdfb   bl     #0x3501a
0348a0 7c4b       ldr    r3, [pc, #0x1f0]    ; @034a94 = 0xfffff464
0348a2 0020       movs   r0, #0
0348a4 f358       ldr    r3, [r6, r3]
0348a6 1c68       ldr    r4, [r3]
0348a8 7b4b       ldr    r3, [pc, #0x1ec]    ; @034a98 = 0xfffff818
0348aa f358       ldr    r3, [r6, r3]
0348ac 1856       ldrsb  r0, [r3, r0]
0348ae 2ef011fc   bl     #0x630d4
0348b2 0106       lsls   r1, r0, #0x18
0348b4 0916       asrs   r1, r1, #0x18
0348b6 201c       adds   r0, r4, #0
0348b8 059a       ldr    r2, [sp, #0x14]
0348ba 2bf0d9f8   bl     #0x5fa70
0348be 00f0a0fb   bl     #0x35002
0348c2 734b       ldr    r3, [pc, #0x1cc]    ; @034a90 = 0xfffff42c
0348c4 3f04       lsls   r7, r7, #0x10
0348c6 3f14       asrs   r7, r7, #0x10
0348c8 f358       ldr    r3, [r6, r3]
0348ca fa00       lsls   r2, r7, #3
0348cc d719       adds   r7, r2, r7
0348ce df19       adds   r7, r3, r7
0348d0 0624       movs   r4, #6
0348d2 3c57       ldrsb  r4, [r7, r4]
0348d4 002c       cmp    r4, #0
0348d6 14d1       bne    #0x34902
0348d8 0523       movs   r3, #5
0348da fb56       ldrsb  r3, [r7, r3]
0348dc 0c20       movs   r0, #0xc
0348de 002b       cmp    r3, #0
0348e0 00d1       bne    #0x348e4
0348e2 22e3       b      #0x34f2a
0348e4 6d4a       ldr    r2, [pc, #0x1b4]    ; @034a9c = 0x4182a
0348e6 0423       movs   r3, #4
0348e8 0121       movs   r1, #1
0348ea 4942       rsbs   r1, r1, #0
0348ec 0193       str    r3, [sp, #4]
0348ee 7a44       add    r2, pc
0348f0 6b4b       ldr    r3, [pc, #0x1ac]    ; @034aa0 = 0xfff9d7
0348f2 201c       adds   r0, r4, #0
0348f4 0091       str    r1, [sp]
0348f6 f6f71dfd   bl     #0x2b334
0348fa 6a4b       ldr    r3, [pc, #0x1a8]    ; @034aa4 = 0xfffff384
0348fc f358       ldr    r3, [r6, r3]
0348fe 1c70       strb   r4, [r3]
034900 7fe3       b      #0x35002
034902 694a       ldr    r2, [pc, #0x1a4]    ; @034aa8 = 0x4181d
034904 0121       movs   r1, #1
034906 4942       rsbs   r1, r1, #0
034908 7a44       add    r2, pc
03490a 19e3       b      #0x34f40
03490c 002b       cmp    r3, #0
03490e 01d1       bne    #0x34914
034910 00f0acfb   bl     #0x3506c
034914 654b       ldr    r3, [pc, #0x194]    ; @034aac = 0xfffff83c
034916 f358       ldr    r3, [r6, r3]
034918 1f78       ldrb   r7, [r3]
03491a 5e4b       ldr    r3, [pc, #0x178]    ; @034a94 = 0xfffff464
03491c 3f06       lsls   r7, r7, #0x18
03491e f458       ldr    r4, [r6, r3]
034920 3f16       asrs   r7, r7, #0x18
034922 391c       adds   r1, r7, #0
034924 2068       ldr    r0, [r4]
034926 2af0a5ff   bl     #0x5f874
03492a 0028       cmp    r0, #0
03492c 24d0       beq    #0x34978
03492e 032f       cmp    r7, #3
034930 00d0       beq    #0x34934
034932 66e3       b      #0x35002
034934 534b       ldr    r3, [pc, #0x14c]    ; @034a84 = 0xfffff70c
034936 f558       ldr    r5, [r6, r3]
034938 d426       movs   r6, #0xd4
03493a 7600       lsls   r6, r6, #1
03493c a85f       ldrsh  r0, [r5, r6]
03493e 2ef0a9ff   bl     #0x63894
034942 0028       cmp    r0, #0
034944 00d0       beq    #0x34948
034946 5ce3       b      #0x35002
034948 9f22       movs   r2, #0x9f
03494a 5200       lsls   r2, r2, #1
03494c d426       movs   r6, #0xd4
03494e aa18       adds   r2, r5, r2
034950 7600       lsls   r6, r6, #1
034952 0592       str    r2, [sp, #0x14]
034954 a919       adds   r1, r5, r6
034956 101c       adds   r0, r2, #0
034958 6a22       movs   r2, #0x6a
03495a e6f7d4e9   blx    #0x1ad04
03495e 2068       ldr    r0, [r4]
034960 0421       movs   r1, #4
034962 2bf029f8   bl     #0x5f9b8
034966 0123       movs   r3, #1
034968 5b42       rsbs   r3, r3, #0
03496a ab53       strh   r3, [r5, r6]
03496c 2068       ldr    r0, [r4]
03496e 0599       ldr    r1, [sp, #0x14]
034970 3a1c       adds   r2, r7, #0
034972 31f035fe   bl     #0x665e0
034976 44e3       b      #0x35002
034978 4d4a       ldr    r2, [pc, #0x134]    ; @034ab0 = 0x417b2
03497a 0121       movs   r1, #1
03497c 4942       rsbs   r1, r1, #0
03497e 0123       movs   r3, #1
034980 7a44       add    r2, pc
034982 0091       str    r1, [sp]
034984 0193       str    r3, [sp, #4]
034986 49e1       b      #0x34c1c
034988 414b       ldr    r3, [pc, #0x104]    ; @034a90 = 0xfffff42c
03498a 3c04       lsls   r4, r7, #0x10
03498c 2414       asrs   r4, r4, #0x10
03498e f358       ldr    r3, [r6, r3]
034990 e200       lsls   r2, r4, #3
034992 1219       adds   r2, r2, r4
034994 d25c       ldrb   r2, [r2, r3]
034996 1306       lsls   r3, r2, #0x18
034998 1b16       asrs   r3, r3, #0x18
03499a 182a       cmp    r2, #0x18
03499c 00d1       bne    #0x349a0
03499e cee0       b      #0x34b3e
0349a0 1e2b       cmp    r3, #0x1e
0349a2 00d0       beq    #0x349a6
0349a4 f7e0       b      #0x34b96
0349a6 434b       ldr    r3, [pc, #0x10c]    ; @034ab4 = 0xfffffcec
0349a8 ff18       adds   r7, r7, r3
0349aa 3a04       lsls   r2, r7, #0x10
0349ac 120c       lsrs   r2, r2, #0x10
0349ae 0b2a       cmp    r2, #0xb
0349b0 11d8       bhi    #0x349d6
0349b2 3b04       lsls   r3, r7, #0x10
0349b4 404a       ldr    r2, [pc, #0x100]    ; @034ab8 = 0x99d
0349b6 0127       movs   r7, #1
0349b8 1b14       asrs   r3, r3, #0x10
0349ba 381c       adds   r0, r7, #0
0349bc 9840       lsls   r0, r3
0349be 1042       tst    r0, r2
0349c0 09d0       beq    #0x349d6
0349c2 fff727fe   bl     #0x34614
0349c6 0028       cmp    r0, #0
0349c8 05d1       bne    #0x349d6
0349ca 3c4a       ldr    r2, [pc, #0xf0]    ; @034abc = 0x4176f
0349cc 7942       rsbs   r1, r7, #0
0349ce 0091       str    r1, [sp]
0349d0 7a44       add    r2, pc
0349d2 0197       str    r7, [sp, #4]
0349d4 aae0       b      #0x34b2c
0349d6 0020       movs   r0, #0
0349d8 f2f7fefe   bl     #0x277d8
0349dc 201c       adds   r0, r4, #0
0349de 2ef08bfb   bl     #0x630f8
0349e2 0738       subs   r0, #7
0349e4 0d28       cmp    r0, #0xd
0349e6 00d9       bls    #0x349ea
0349e8 a4e0       b      #0x34b34
0349ea 39f0d1ff   bl     #0x6e990
; ---- tabla @0349ee ----
07090b0d14a3757b26a3a3868f37
0349fc 0520       movs   r0, #5
0349fe 12e0       b      #0x34a26
034a00 0620       movs   r0, #6
034a02 10e0       b      #0x34a26
034a04 0720       movs   r0, #7
034a06 0ee0       b      #0x34a26
034a08 0c20       movs   r0, #0xc
034a0a 2ff0d3fc   bl     #0x643b4
034a0e 1220       movs   r0, #0x12
034a10 f5f700fa   bl     #0x29e14
034a14 2ae3       b      #0x3506c
034a16 a120       movs   r0, #0xa1
034a18 8000       lsls   r0, r0, #2
034a1a 0121       movs   r1, #1
034a1c 30f02afb   bl     #0x65074
034a20 0228       cmp    r0, #2
034a22 05d1       bne    #0x34a30
034a24 0420       movs   r0, #4
034a26 f2f7d7fe   bl     #0x277d8
034a2a 2548       ldr    r0, [pc, #0x94]    ; @034ac0 = 0x4184d
034a2c 7844       add    r0, pc
034a2e 06e3       b      #0x3503e
034a30 244a       ldr    r2, [pc, #0x90]    ; @034ac4 = 0x41716
034a32 0121       movs   r1, #1
034a34 4942       rsbs   r1, r1, #0
034a36 7a44       add    r2, pc
034a38 0be0       b      #0x34a52
034a3a 234b       ldr    r3, [pc, #0x8c]    ; @034ac8 = 0xfffff444
034a3c f358       ldr    r3, [r6, r3]
034a3e 1b78       ldrb   r3, [r3]
034a40 1b06       lsls   r3, r3, #0x18
034a42 1b16       asrs   r3, r3, #0x18
034a44 6f2b       cmp    r3, #0x6f
034a46 00dc       bgt    #0x34a4a
034a48 f7e2       b      #0x3503a
034a4a 204a       ldr    r2, [pc, #0x80]    ; @034acc = 0x41709
034a4c 0121       movs   r1, #1
034a4e 4942       rsbs   r1, r1, #0
034a50 7a44       add    r2, pc
034a52 0123       movs   r3, #1
034a54 0091       str    r1, [sp]
034a56 0193       str    r3, [sp, #4]
034a58 0020       movs   r0, #0
034a5a 67e0       b      #0x34b2c
034a5c 1c4b       ldr    r3, [pc, #0x70]    ; @034ad0 = 0xfffff974
034a5e f358       ldr    r3, [r6, r3]
034a60 1b78       ldrb   r3, [r3]
034a62 1b06       lsls   r3, r3, #0x18
034a64 1b16       asrs   r3, r3, #0x18
034a66 3f2b       cmp    r3, #0x3f
034a68 00dc       bgt    #0x34a6c
034a6a e6e2       b      #0x3503a
034a6c 194a       ldr    r2, [pc, #0x64]    ; @034ad4 = 0x416e7
034a6e 0121       movs   r1, #1
034a70 4942       rsbs   r1, r1, #0
034a72 7a44       add    r2, pc
034a74 ede7       b      #0x34a52
034a76 c046       mov    r8, r8
034a78 2c57       ldrsb  r4, [r5, r4]
034a7a 0400       movs   r4, r0
034a7c 40f4ffff   bl     #0xffc75a7e
034a80 70f7ffff   bl     #0xfffa5a82
034a84 0cf7ffff   bl     #0xfff41a86
034a88 f0f5ffff   bl     #0xffe25a8a
034a8c 38f7ffff   bl     #0xfff6da8e
034a90 2cf4ffff   bl     #0xffc61a92
034a94 64f4ffff   bl     #0xffc99a96
034a98 18f8ffff   ldrb   pc, [r8, #0xff]!
034a9c 2a18       adds   r2, r5, r0
034a9e 0400       movs   r4, r0
; ==== reanuda @0x34ad8 (tras literal pool) ====
034ad8 2ef06cfd   bl     #0x635b4
034adc 0028       cmp    r0, #0
034ade 00d0       beq    #0x34ae2
034ae0 abe2       b      #0x3503a
034ae2 27e0       b      #0x34b34
034ae4 b34a       ldr    r2, [pc, #0x2cc]    ; @034db4 = 0xfffff738
034ae6 0023       movs   r3, #0
034ae8 b258       ldr    r2, [r6, r2]
034aea d156       ldrsb  r1, [r2, r3]
034aec 0029       cmp    r1, #0
034aee 00dd       ble    #0x34af2
034af0 a3e2       b      #0x3503a
034af2 0133       adds   r3, #1
034af4 622b       cmp    r3, #0x62
034af6 f8d1       bne    #0x34aea
034af8 1ce0       b      #0x34b34
034afa af4b       ldr    r3, [pc, #0x2bc]    ; @034db8 = 0xfffff464
034afc 0122       movs   r2, #1
034afe 201c       adds   r0, r4, #0
034b00 f358       ldr    r3, [r6, r3]
034b02 5242       rsbs   r2, r2, #0
034b04 1968       ldr    r1, [r3]
034b06 2ef023fb   bl     #0x63150
034b0a afe2       b      #0x3506c
034b0c 2868       ldr    r0, [r5]
034b0e 31f0edfe   bl     #0x668ec
034b12 0028       cmp    r0, #0
034b14 03d0       beq    #0x34b1e
034b16 0820       movs   r0, #8
034b18 f2f75efe   bl     #0x277d8
034b1c 8de2       b      #0x3503a
034b1e a74a       ldr    r2, [pc, #0x29c]    ; @034dbc = 0x41640
034b20 0121       movs   r1, #1
034b22 4942       rsbs   r1, r1, #0
034b24 0123       movs   r3, #1
034b26 7a44       add    r2, pc
034b28 0091       str    r1, [sp]
034b2a 0193       str    r3, [sp, #4]
034b2c a44b       ldr    r3, [pc, #0x290]    ; @034dc0 = 0xf03300
034b2e f6f701fc   bl     #0x2b334
034b32 9be2       b      #0x3506c
034b34 a34a       ldr    r2, [pc, #0x28c]    ; @034dc4 = 0x41639
034b36 0121       movs   r1, #1
034b38 4942       rsbs   r1, r1, #0
034b3a 7a44       add    r2, pc
034b3c 00e2       b      #0x34f40
034b3e fff769fd   bl     #0x34614
034b42 a14b       ldr    r3, [pc, #0x284]    ; @034dc8 = 0x309
034b44 0125       movs   r5, #1
034b46 6d42       rsbs   r5, r5, #0
034b48 9c42       cmp    r4, r3
034b4a 05d1       bne    #0x34b58
034b4c 9f4b       ldr    r3, [pc, #0x27c]    ; @034dcc = 0xfffff470
034b4e f358       ldr    r3, [r6, r3]
034b50 0021       movs   r1, #0
034b52 5b5e       ldrsh  r3, [r3, r1]
034b54 002b       cmp    r3, #0
034b56 1ad0       beq    #0x34b8e
034b58 0028       cmp    r0, #0
034b5a 18d0       beq    #0x34b8e
034b5c 201c       adds   r0, r4, #0
034b5e 1af061fb   bl     #0x4f224
034b62 0028       cmp    r0, #0
034b64 0dd0       beq    #0x34b82
034b66 944b       ldr    r3, [pc, #0x250]    ; @034db8 = 0xfffff464
034b68 0125       movs   r5, #1
034b6a 6d42       rsbs   r5, r5, #0
034b6c f358       ldr    r3, [r6, r3]
034b6e 201c       adds   r0, r4, #0
034b70 2a1c       adds   r2, r5, #0
034b72 1968       ldr    r1, [r3]
034b74 2ef0ecfa   bl     #0x63150
034b78 0028       cmp    r0, #0
034b7a 1cd1       bne    #0x34bb6
034b7c 944a       ldr    r2, [pc, #0x250]    ; @034dd0 = 0x41601
034b7e 7a44       add    r2, pc
034b80 22e0       b      #0x34bc8
034b82 944a       ldr    r2, [pc, #0x250]    ; @034dd4 = 0x41604
034b84 0123       movs   r3, #1
034b86 0095       str    r5, [sp]
034b88 7a44       add    r2, pc
034b8a 0193       str    r3, [sp, #4]
034b8c fde0       b      #0x34d8a
034b8e 924a       ldr    r2, [pc, #0x248]    ; @034dd8 = 0x415ad
034b90 0095       str    r5, [sp]
034b92 7a44       add    r2, pc
034b94 f6e0       b      #0x34d84
034b96 201c       adds   r0, r4, #0
034b98 1af044fb   bl     #0x4f224
034b9c 0125       movs   r5, #1
034b9e 6d42       rsbs   r5, r5, #0
034ba0 0028       cmp    r0, #0
034ba2 0fd0       beq    #0x34bc4
034ba4 844b       ldr    r3, [pc, #0x210]    ; @034db8 = 0xfffff464
034ba6 201c       adds   r0, r4, #0
034ba8 2a1c       adds   r2, r5, #0
034baa f358       ldr    r3, [r6, r3]
034bac 1968       ldr    r1, [r3]
034bae 2ef0cffa   bl     #0x63150
034bb2 0028       cmp    r0, #0
034bb4 03d0       beq    #0x34bbe
034bb6 201c       adds   r0, r4, #0
034bb8 1af06cfb   bl     #0x4f294
034bbc 21e2       b      #0x35002
034bbe 874a       ldr    r2, [pc, #0x21c]    ; @034ddc = 0x415bf
034bc0 7a44       add    r2, pc
034bc2 01e0       b      #0x34bc8
034bc4 864a       ldr    r2, [pc, #0x218]    ; @034de0 = 0x415c6
034bc6 7a44       add    r2, pc
034bc8 0123       movs   r3, #1
034bca 0095       str    r5, [sp]
034bcc 0193       str    r3, [sp, #4]
034bce 291c       adds   r1, r5, #0
034bd0 24e0       b      #0x34c1c
034bd2 844b       ldr    r3, [pc, #0x210]    ; @034de4 = 0xfffff714
034bd4 0024       movs   r4, #0
034bd6 0d20       movs   r0, #0xd
034bd8 f358       ldr    r3, [r6, r3]
034bda 1c70       strb   r4, [r3]
034bdc f5f71af9   bl     #0x29e14
034be0 814b       ldr    r3, [pc, #0x204]    ; @034de8 = 0xfffff520
034be2 824a       ldr    r2, [pc, #0x208]    ; @034dec = 0xfffff814
034be4 f358       ldr    r3, [r6, r3]
034be6 b558       ldr    r5, [r6, r2]
034be8 1b78       ldrb   r3, [r3]
034bea 1b06       lsls   r3, r3, #0x18
034bec 1b16       asrs   r3, r3, #0x18
034bee 042b       cmp    r3, #4
034bf0 18d1       bne    #0x34c24
034bf2 0323       movs   r3, #3
034bf4 2b70       strb   r3, [r5]
034bf6 6f4b       ldr    r3, [pc, #0x1bc]    ; @034db4 = 0xfffff738
034bf8 f258       ldr    r2, [r6, r3]
034bfa 7d4b       ldr    r3, [pc, #0x1f4]    ; @034df0 = 0xfffff7c4
034bfc f358       ldr    r3, [r6, r3]
034bfe 1b78       ldrb   r3, [r3]
034c00 1b06       lsls   r3, r3, #0x18
034c02 1b16       asrs   r3, r3, #0x18
034c04 d356       ldrsb  r3, [r2, r3]
034c06 a342       cmp    r3, r4
034c08 00dd       ble    #0x34c0c
034c0a fae1       b      #0x35002
034c0c 794a       ldr    r2, [pc, #0x1e4]    ; @034df4 = 0x41585
034c0e 0121       movs   r1, #1
034c10 4942       rsbs   r1, r1, #0
034c12 0123       movs   r3, #1
034c14 7a44       add    r2, pc
034c16 0091       str    r1, [sp]
034c18 0193       str    r3, [sp, #4]
034c1a 201c       adds   r0, r4, #0
034c1c 684b       ldr    r3, [pc, #0x1a0]    ; @034dc0 = 0xf03300
034c1e f6f789fb   bl     #0x2b334
034c22 eee1       b      #0x35002
034c24 3804       lsls   r0, r7, #0x10
034c26 0014       asrs   r0, r0, #0x10
034c28 2df082fe   bl     #0x62930
034c2c 2870       strb   r0, [r5]
034c2e e8e1       b      #0x35002
034c30 6d4b       ldr    r3, [pc, #0x1b4]    ; @034de8 = 0xfffff520
034c32 0025       movs   r5, #0
034c34 3f04       lsls   r7, r7, #0x10
034c36 f358       ldr    r3, [r6, r3]
034c38 3f14       asrs   r7, r7, #0x10
034c3a 1c78       ldrb   r4, [r3]
034c3c 6c4b       ldr    r3, [pc, #0x1b0]    ; @034df0 = 0xfffff7c4
034c3e 2406       lsls   r4, r4, #0x18
034c40 f058       ldr    r0, [r6, r3]
034c42 6d4b       ldr    r3, [pc, #0x1b4]    ; @034df8 = 0xfffff710
034c44 2416       asrs   r4, r4, #0x18
034c46 4557       ldrsb  r5, [r0, r5]
034c48 f158       ldr    r1, [r6, r3]
034c4a 0023       movs   r3, #0
034c4c 8a1c       adds   r2, r1, #2
034c4e 901e       subs   r0, r2, #2
034c50 042c       cmp    r4, #4
034c52 09d1       bne    #0x34c68
034c54 0078       ldrb   r0, [r0]
034c56 0006       lsls   r0, r0, #0x18
034c58 0016       asrs   r0, r0, #0x18
034c5a 0328       cmp    r0, #3
034c5c 14d1       bne    #0x34c88
034c5e 0026       movs   r6, #0
034c60 905f       ldrsh  r0, [r2, r6]
034c62 a842       cmp    r0, r5
034c64 10d1       bne    #0x34c88
034c66 08e0       b      #0x34c7a
034c68 0078       ldrb   r0, [r0]
034c6a 0028       cmp    r0, #0
034c6c 01d0       beq    #0x34c72
034c6e 0128       cmp    r0, #1
034c70 0ad1       bne    #0x34c88
034c72 0026       movs   r6, #0
034c74 905f       ldrsh  r0, [r2, r6]
034c76 b842       cmp    r0, r7
034c78 06d1       bne    #0x34c88
034c7a 0a22       movs   r2, #0xa
034c7c 5343       muls   r3, r2, r3
034c7e c918       adds   r1, r1, r3
034c80 0123       movs   r3, #1
034c82 5b42       rsbs   r3, r3, #0
034c84 4b80       strh   r3, [r1, #2]
034c86 bce1       b      #0x35002
034c88 0133       adds   r3, #1
034c8a 0a32       adds   r2, #0xa
034c8c 082b       cmp    r3, #8
034c8e ded1       bne    #0x34c4e
034c90 b7e1       b      #0x35002
034c92 5a4a       ldr    r2, [pc, #0x168]    ; @034dfc = 0x4150c
034c94 0121       movs   r1, #1
034c96 4942       rsbs   r1, r1, #0
034c98 1023       movs   r3, #0x10
034c9a 7a44       add    r2, pc
034c9c 0091       str    r1, [sp]
034c9e 0193       str    r3, [sp, #4]
034ca0 0020       movs   r0, #0
034ca2 574b       ldr    r3, [pc, #0x15c]    ; @034e00 = 0xfff9d7
034ca4 f6f746fb   bl     #0x2b334
034ca8 564b       ldr    r3, [pc, #0x158]    ; @034e04 = 0xfffff384
034caa 0022       movs   r2, #0
034cac f358       ldr    r3, [r6, r3]
034cae fde0       b      #0x34eac
034cb0 554b       ldr    r3, [pc, #0x154]    ; @034e08 = 0xfffff83c
034cb2 0020       movs   r0, #0
034cb4 f358       ldr    r3, [r6, r3]
034cb6 1856       ldrsb  r0, [r3, r0]
034cb8 2ff07cfb   bl     #0x643b4
034cbc 0b20       movs   r0, #0xb
034cbe f5f7a9f8   bl     #0x29e14
034cc2 9ee1       b      #0x35002
034cc4 4a4b       ldr    r3, [pc, #0x128]    ; @034df0 = 0xfffff7c4
034cc6 3b4a       ldr    r2, [pc, #0xec]    ; @034db4 = 0xfffff738
034cc8 f358       ldr    r3, [r6, r3]
034cca b158       ldr    r1, [r6, r2]
034ccc 4f4a       ldr    r2, [pc, #0x13c]    ; @034e0c = 0xfffff718
034cce 1b78       ldrb   r3, [r3]
034cd0 1b06       lsls   r3, r3, #0x18
034cd2 1b16       asrs   r3, r3, #0x18
034cd4 cf5c       ldrb   r7, [r1, r3]
034cd6 0497       str    r7, [sp, #0x10]
034cd8 b258       ldr    r2, [r6, r2]
034cda 3806       lsls   r0, r7, #0x18
034cdc 0016       asrs   r0, r0, #0x18
034cde 9446       mov    ip, r2
034ce0 1a22       movs   r2, #0x1a
034ce2 5a43       muls   r2, r3, r2
034ce4 6244       add    r2, ip
034ce6 1025       movs   r5, #0x10
034ce8 545f       ldrsh  r4, [r2, r5]
034cea 6546       mov    r5, ip
034cec 0691       str    r1, [sp, #0x18]
034cee 0594       str    r4, [sp, #0x14]
034cf0 059f       ldr    r7, [sp, #0x14]
034cf2 0124       movs   r4, #1
034cf4 6442       rsbs   r4, r4, #0
034cf6 0995       str    r5, [sp, #0x24]
034cf8 b842       cmp    r0, r7
034cfa 02d1       bne    #0x34d02
034cfc 444a       ldr    r2, [pc, #0x110]    ; @034e10 = 0x414b5
034cfe 7a44       add    r2, pc
034d00 0ae0       b      #0x34d18
034d02 2d48       ldr    r0, [pc, #0xb4]    ; @034db8 = 0xfffff464
034d04 3058       ldr    r0, [r6, r0]
034d06 0068       ldr    r0, [r0]
034d08 071c       adds   r7, r0, #0
034d0a c437       adds   r7, #0xc4
034d0c 3f68       ldr    r7, [r7]
034d0e 0397       str    r7, [sp, #0xc]
034d10 002f       cmp    r7, #0
034d12 07dc       bgt    #0x34d24
034d14 3f4a       ldr    r2, [pc, #0xfc]    ; @034e14 = 0x414aa
034d16 7a44       add    r2, pc
034d18 0123       movs   r3, #1
034d1a 0094       str    r4, [sp]
034d1c 0193       str    r3, [sp, #4]
034d1e 0020       movs   r0, #0
034d20 211c       adds   r1, r4, #0
034d22 7be7       b      #0x34c1c
034d24 9025       movs   r5, #0x90
034d26 2d18       adds   r5, r5, r0
034d28 ac46       mov    ip, r5
034d2a 1225       movs   r5, #0x12
034d2c 575f       ldrsh  r7, [r2, r5]
034d2e 0597       str    r7, [sp, #0x14]
034d30 6746       mov    r7, ip
034d32 0025       movs   r5, #0
034d34 7f5f       ldrsh  r7, [r7, r5]
034d36 bc46       mov    ip, r7
034d38 059f       ldr    r7, [sp, #0x14]
034d3a 6745       cmp    r7, ip
034d3c 02dd       ble    #0x34d44
034d3e 364a       ldr    r2, [pc, #0xd8]    ; @034e18 = 0x40e67
034d40 7a44       add    r2, pc
034d42 e9e7       b      #0x34d18
034d44 1627       movs   r7, #0x16
034d46 d55f       ldrsh  r5, [r2, r7]
034d48 ac46       mov    ip, r5
034d4a 002d       cmp    r5, #0
034d4c 07db       blt    #0x34d5e
034d4e 1425       movs   r5, #0x14
034d50 525f       ldrsh  r2, [r2, r5]
034d52 8a56       ldrsb  r2, [r1, r2]
034d54 6245       cmp    r2, ip
034d56 02da       bge    #0x34d5e
034d58 304a       ldr    r2, [pc, #0xc0]    ; @034e1c = 0x41473
034d5a 7a44       add    r2, pc
034d5c dce7       b      #0x34d18
034d5e 1a22       movs   r2, #0x1a
034d60 5a43       muls   r2, r3, r2
034d62 099f       ldr    r7, [sp, #0x24]
034d64 ba18       adds   r2, r7, r2
034d66 1821       movs   r1, #0x18
034d68 525e       ldrsh  r2, [r2, r1]
034d6a 002a       cmp    r2, #0
034d6c 0fdd       ble    #0x34d8e
034d6e 2c49       ldr    r1, [pc, #0xb0]    ; @034e20 = 0xfffff978
034d70 2c4d       ldr    r5, [pc, #0xb0]    ; @034e24 = 0xfffff97c
034d72 7158       ldr    r1, [r6, r1]
034d74 7659       ldr    r6, [r6, r5]
034d76 f656       ldrsb  r6, [r6, r3]
034d78 8957       ldrsb  r1, [r1, r6]
034d7a 9142       cmp    r1, r2
034d7c 07da       bge    #0x34d8e
034d7e 2a4a       ldr    r2, [pc, #0xa8]    ; @034e28 = 0x41458
034d80 0094       str    r4, [sp]
034d82 7a44       add    r2, pc
034d84 0123       movs   r3, #1
034d86 0193       str    r3, [sp, #4]
034d88 0020       movs   r0, #0
034d8a 5942       rsbs   r1, r3, #0
034d8c 46e7       b      #0x34c1c
034d8e 039f       ldr    r7, [sp, #0xc]
034d90 049d       ldr    r5, [sp, #0x10]
034d92 069e       ldr    r6, [sp, #0x18]
034d94 021c       adds   r2, r0, #0
034d96 c432       adds   r2, #0xc4
034d98 013f       subs   r7, #1
034d9a 0135       adds   r5, #1
034d9c 1760       str    r7, [r2]
034d9e f554       strb   r5, [r6, r3]
034da0 28f0e8f9   bl     #0x5d174
034da4 214a       ldr    r2, [pc, #0x84]    ; @034e2c = 0x41467
034da6 0123       movs   r3, #1
034da8 0094       str    r4, [sp]
034daa 7a44       add    r2, pc
034dac 0193       str    r3, [sp, #4]
034dae 0020       movs   r0, #0
034db0 5942       rsbs   r1, r3, #0
034db2 b7e0       b      #0x34f24
034db4 38f7ffff   bl     #0xfff6ddb6
034db8 64f4ffff   bl     #0xffc99dba
034dbc 4016       asrs   r0, r0, #0x19
034dbe 0400       movs   r4, r0
034dc0 0033       adds   r3, #0
034dc2 f000       lsls   r0, r6, #3
034dc4 3916       asrs   r1, r7, #0x18
034dc6 0400       movs   r4, r0
034dc8 0903       lsls   r1, r1, #0xc
034dca 0000       movs   r0, r0
034dcc 70f4ffff   bl     #0xffca5dce
034dd0 0116       asrs   r1, r0, #0x18
034dd2 0400       movs   r4, r0
034dd4 0416       asrs   r4, r0, #0x18
034dd6 0400       movs   r4, r0
034dd8 ad15       asrs   r5, r5, #0x16
034dda 0400       movs   r4, r0
034ddc bf15       asrs   r7, r7, #0x16
034dde 0400       movs   r4, r0
034de0 c615       asrs   r6, r0, #0x17
034de2 0400       movs   r4, r0
034de4 14f7ffff   bl     #0xfff49de6
034de8 20f5ffff   bl     #0xffd55dea
034dec 14f8ffff   ldrb   pc, [r4, #0xff]!
034df0 c4f7ffff   bl     #0xffff9df2
034df4 8515       asrs   r5, r0, #0x16
034df6 0400       movs   r4, r0
034df8 10f7ffff   bl     #0xfff45dfa
034dfc 0c15       asrs   r4, r1, #0x14
034dfe 0400       movs   r4, r0
; stopped at 034e00
; ==== reanuda2 @0x34e08 (tras pool 2) ====
034e08 3cf8ffff   ldrh   pc, [ip, #0xff]!
034e0c 18f7ffff   bl     #0xfff4de0e
034e10 b514       asrs   r5, r6, #0x12
034e12 0400       movs   r4, r0
034e14 aa14       asrs   r2, r5, #0x12
034e16 0400       movs   r4, r0
034e18 670e       lsrs   r7, r4, #0x19
034e1a 0400       movs   r4, r0
034e1c 7314       asrs   r3, r6, #0x11
034e1e 0400       movs   r4, r0
; stopped at 034e20
; ==== reanuda3 @0x34e30 ====
034e30 934b       ldr    r3, [pc, #0x24c]    ; @035080 = 0xfffff980
034e32 6a27       movs   r7, #0x6a
034e34 3a1c       adds   r2, r7, #0
034e36 f358       ldr    r3, [r6, r3]
034e38 0021       movs   r1, #0
034e3a 181c       adds   r0, r3, #0
034e3c 0593       str    r3, [sp, #0x14]
034e3e e5f768ef   blx    #0x1ad10
034e42 904b       ldr    r3, [pc, #0x240]    ; @035084 = 0xfffff520
034e44 f358       ldr    r3, [r6, r3]
034e46 1a78       ldrb   r2, [r3]
034e48 1306       lsls   r3, r2, #0x18
034e4a 1b16       asrs   r3, r3, #0x18
034e4c 012a       cmp    r2, #1
034e4e 10d1       bne    #0x34e72
034e50 8d4b       ldr    r3, [pc, #0x234]    ; @035088 = 0xfffff83c
034e52 0598       ldr    r0, [sp, #0x14]
034e54 3a1c       adds   r2, r7, #0
034e56 f358       ldr    r3, [r6, r3]
034e58 1c78       ldrb   r4, [r3]
034e5a 8c4b       ldr    r3, [pc, #0x230]    ; @03508c = 0xfffff70c
034e5c 2106       lsls   r1, r4, #0x18
034e5e 0916       asrs   r1, r1, #0x18
034e60 7943       muls   r1, r7, r1
034e62 f358       ldr    r3, [r6, r3]
034e64 5918       adds   r1, r3, r1
034e66 e5f74eef   blx    #0x1ad04
034e6a 894b       ldr    r3, [pc, #0x224]    ; @035090 = 0xfffff830
034e6c f358       ldr    r3, [r6, r3]
034e6e 1c70       strb   r4, [r3]
034e70 15e0       b      #0x34e9e
034e72 022b       cmp    r3, #2
034e74 13d1       bne    #0x34e9e
034e76 874b       ldr    r3, [pc, #0x21c]    ; @035094 = 0xfffff818
034e78 3a1c       adds   r2, r7, #0
034e7a f358       ldr    r3, [r6, r3]
034e7c 1b78       ldrb   r3, [r3]
034e7e 1b06       lsls   r3, r3, #0x18
034e80 1b16       asrs   r3, r3, #0x18
034e82 0693       str    r3, [sp, #0x18]
034e84 0698       ldr    r0, [sp, #0x18]
034e86 844b       ldr    r3, [pc, #0x210]    ; @035098 = 0xfffff434
034e88 3c1c       adds   r4, r7, #0
034e8a 4443       muls   r4, r0, r4
034e8c f558       ldr    r5, [r6, r3]
034e8e 0598       ldr    r0, [sp, #0x14]
034e90 2919       adds   r1, r5, r4
034e92 e5f738ef   blx    #0x1ad04
034e96 605f       ldrsh  r0, [r4, r5]
034e98 0699       ldr    r1, [sp, #0x18]
034e9a 2df061ff   bl     #0x62d60
034e9e 1620       movs   r0, #0x16
034ea0 0121       movs   r1, #1
034ea2 f7f785fe   bl     #0x2cbb0
034ea6 7d4b       ldr    r3, [pc, #0x1f4]    ; @03509c = 0xfffff6a4
034ea8 0122       movs   r2, #1
034eaa f358       ldr    r3, [r6, r3]
034eac 1a70       strb   r2, [r3]
034eae a8e0       b      #0x35002
034eb0 7b4b       ldr    r3, [pc, #0x1ec]    ; @0350a0 = 0xfffff6a0
034eb2 f358       ldr    r3, [r6, r3]
034eb4 1b78       ldrb   r3, [r3]
034eb6 033b       subs   r3, #3
034eb8 012b       cmp    r3, #1
034eba 08d9       bls    #0x34ece
034ebc 794b       ldr    r3, [pc, #0x1e4]    ; @0350a4 = 0xfffff784
034ebe 0022       movs   r2, #0
034ec0 f358       ldr    r3, [r6, r3]
034ec2 9a56       ldrsb  r2, [r3, r2]
034ec4 784b       ldr    r3, [pc, #0x1e0]    ; @0350a8 = 0xfffff77c
034ec6 5200       lsls   r2, r2, #1
034ec8 f358       ldr    r3, [r6, r3]
034eca 1b68       ldr    r3, [r3]
034ecc d75a       ldrh   r7, [r2, r3]
034ece 774b       ldr    r3, [pc, #0x1dc]    ; @0350ac = 0xfffff42c
034ed0 3f04       lsls   r7, r7, #0x10
034ed2 3f14       asrs   r7, r7, #0x10
034ed4 f358       ldr    r3, [r6, r3]
034ed6 fa00       lsls   r2, r7, #3
034ed8 d719       adds   r7, r2, r7
034eda df19       adds   r7, r3, r7
034edc 0523       movs   r3, #5
034ede fb56       ldrsb  r3, [r7, r3]
034ee0 0e20       movs   r0, #0xe
034ee2 012b       cmp    r3, #1
034ee4 21d1       bne    #0x34f2a
034ee6 724a       ldr    r2, [pc, #0x1c8]    ; @0350b0 = 0x41330
034ee8 0121       movs   r1, #1
034eea 4942       rsbs   r1, r1, #0
034eec 0423       movs   r3, #4
034eee 7a44       add    r2, pc
034ef0 0091       str    r1, [sp]
034ef2 0193       str    r3, [sp, #4]
034ef4 0020       movs   r0, #0
034ef6 15e0       b      #0x34f24
034ef8 6c4b       ldr    r3, [pc, #0x1b0]    ; @0350ac = 0xfffff42c
034efa 3f04       lsls   r7, r7, #0x10
034efc 3f14       asrs   r7, r7, #0x10
034efe f358       ldr    r3, [r6, r3]
034f00 fa00       lsls   r2, r7, #3
034f02 d719       adds   r7, r2, r7
034f04 df19       adds   r7, r3, r7
034f06 0620       movs   r0, #6
034f08 3856       ldrsb  r0, [r7, r0]
034f0a 0028       cmp    r0, #0
034f0c 14d1       bne    #0x34f38
034f0e 0523       movs   r3, #5
034f10 fb56       ldrsb  r3, [r7, r3]
034f12 012b       cmp    r3, #1
034f14 08d1       bne    #0x34f28
034f16 674a       ldr    r2, [pc, #0x19c]    ; @0350b4 = 0x4130d
034f18 0121       movs   r1, #1
034f1a 4942       rsbs   r1, r1, #0
034f1c 0423       movs   r3, #4
034f1e 7a44       add    r2, pc
034f20 0091       str    r1, [sp]
034f22 0193       str    r3, [sp, #4]
034f24 644b       ldr    r3, [pc, #0x190]    ; @0350b8 = 0xfff9d7
034f26 7ae6       b      #0x34c1e
034f28 0f20       movs   r0, #0xf
034f2a f4f773ff   bl     #0x29e14
034f2e 634b       ldr    r3, [pc, #0x18c]    ; @0350bc = 0xfffff778
034f30 0122       movs   r2, #1
034f32 f358       ldr    r3, [r6, r3]
034f34 1a80       strh   r2, [r3]
034f36 64e0       b      #0x35002
034f38 614a       ldr    r2, [pc, #0x184]    ; @0350c0 = 0x412fa
034f3a 0121       movs   r1, #1
034f3c 4942       rsbs   r1, r1, #0
034f3e 7a44       add    r2, pc
034f40 0123       movs   r3, #1
034f42 0091       str    r1, [sp]
034f44 0193       str    r3, [sp, #4]
034f46 0020       movs   r0, #0
034f48 68e6       b      #0x34c1c
034f4a 5e4b       ldr    r3, [pc, #0x178]    ; @0350c4 = 0xfffff87c
034f4c f358       ldr    r3, [r6, r3]
034f4e 1a78       ldrb   r2, [r3]
034f50 1306       lsls   r3, r2, #0x18
034f52 1b16       asrs   r3, r3, #0x18
034f54 012a       cmp    r2, #1
034f56 05d0       beq    #0x34f64
034f58 022b       cmp    r3, #2
034f5a 05d0       beq    #0x34f68
034f5c 0020       movs   r0, #0
034f5e 002b       cmp    r3, #0
034f60 06d1       bne    #0x34f70
034f62 03e0       b      #0x34f6c
034f64 584b       ldr    r3, [pc, #0x160]    ; @0350c8 = 0xfffff768
034f66 02e0       b      #0x34f6e
034f68 584b       ldr    r3, [pc, #0x160]    ; @0350cc = 0xfffff460
034f6a 00e0       b      #0x34f6e
034f6c 4a4b       ldr    r3, [pc, #0x128]    ; @035098 = 0xfffff434
034f6e f058       ldr    r0, [r6, r3]
034f70 4e4b       ldr    r3, [pc, #0x138]    ; @0350ac = 0xfffff42c
034f72 3f04       lsls   r7, r7, #0x10
034f74 3f14       asrs   r7, r7, #0x10
034f76 f258       ldr    r2, [r6, r3]
034f78 fb00       lsls   r3, r7, #3
034f7a db19       adds   r3, r3, r7
034f7c d318       adds   r3, r2, r3
034f7e 9b79       ldrb   r3, [r3, #6]
034f80 1b06       lsls   r3, r3, #0x18
034f82 1b16       asrs   r3, r3, #0x18
034f84 15d1       bne    #0x34fb2
034f86 434b       ldr    r3, [pc, #0x10c]    ; @035094 = 0xfffff818
034f88 0021       movs   r1, #0
034f8a f458       ldr    r4, [r6, r3]
034f8c 6156       ldrsb  r1, [r4, r1]
034f8e 30f0dffb   bl     #0x65750
034f92 0028       cmp    r0, #0
034f94 05d0       beq    #0x34fa2
034f96 0021       movs   r1, #0
034f98 6156       ldrsb  r1, [r4, r1]
034f9a 381c       adds   r0, r7, #0
034f9c 2df0e0fe   bl     #0x62d60
034fa0 12e0       b      #0x34fc8
034fa2 4b4a       ldr    r2, [pc, #0x12c]    ; @0350d0 = 0x4129b
034fa4 0121       movs   r1, #1
034fa6 4942       rsbs   r1, r1, #0
034fa8 0123       movs   r3, #1
034faa 7a44       add    r2, pc
034fac 0091       str    r1, [sp]
034fae 0193       str    r3, [sp, #4]
034fb0 07e0       b      #0x34fc2
034fb2 484a       ldr    r2, [pc, #0x120]    ; @0350d4 = 0x41298
034fb4 0121       movs   r1, #1
034fb6 4942       rsbs   r1, r1, #0
034fb8 0123       movs   r3, #1
034fba 7a44       add    r2, pc
034fbc 0091       str    r1, [sp]
034fbe 0193       str    r3, [sp, #4]
034fc0 0020       movs   r0, #0
034fc2 454b       ldr    r3, [pc, #0x114]    ; @0350d8 = 0xf03300
034fc4 f6f7b6f9   bl     #0x2b334
034fc8 381c       adds   r0, r7, #0
034fca 18e0       b      #0x34ffe
034fcc 434b       ldr    r3, [pc, #0x10c]    ; @0350dc = 0xfffff8c4
034fce 0020       movs   r0, #0
034fd0 f458       ldr    r4, [r6, r3]
034fd2 2056       ldrsb  r0, [r4, r0]
034fd4 30f0d2f9   bl     #0x6537c
034fd8 0028       cmp    r0, #0
034fda 04d0       beq    #0x34fe6
034fdc 0020       movs   r0, #0
034fde 2056       ldrsb  r0, [r4, r0]
034fe0 2df0fafb   bl     #0x627d8
034fe4 09e0       b      #0x34ffa
034fe6 3e4a       ldr    r2, [pc, #0xf8]    ; @0350e0 = 0x401e6
034fe8 0123       movs   r3, #1
034fea 0121       movs   r1, #1
034fec 4942       rsbs   r1, r1, #0
034fee 0193       str    r3, [sp, #4]
034ff0 7a44       add    r2, pc
034ff2 394b       ldr    r3, [pc, #0xe4]    ; @0350d8 = 0xf03300
034ff4 0091       str    r1, [sp]
034ff6 f6f79df9   bl     #0x2b334
034ffa 3804       lsls   r0, r7, #0x10
034ffc 0014       asrs   r0, r0, #0x10
034ffe f3f7a3fa   bl     #0x28548
035002 0798       ldr    r0, [sp, #0x1c]
035004 f4f7bafd   bl     #0x29b7c
035008 30e0       b      #0x3506c
03500a 0023       movs   r3, #0
03500c fb56       ldrsb  r3, [r7, r3]
03500e 012b       cmp    r3, #1
035010 01d0       beq    #0x35016
035012 fff745fc   bl     #0x348a0
035016 fff723fc   bl     #0x34860
03501a 324a       ldr    r2, [pc, #0xc8]    ; @0350e4 = 0x4123d
03501c 0a23       movs   r3, #0xa
03501e 0121       movs   r1, #1
035020 4942       rsbs   r1, r1, #0
035022 7a44       add    r2, pc
035024 0193       str    r3, [sp, #4]
035026 0020       movs   r0, #0
035028 234b       ldr    r3, [pc, #0x8c]    ; @0350b8 = 0xfff9d7
03502a 0091       str    r1, [sp]
03502c f6f782f9   bl     #0x2b334
035030 2d4b       ldr    r3, [pc, #0xb4]    ; @0350e8 = 0xfffff384
035032 0022       movs   r2, #0
035034 f358       ldr    r3, [r6, r3]
035036 1a70       strb   r2, [r3]
035038 18e0       b      #0x3506c
03503a 2c48       ldr    r0, [pc, #0xb0]    ; @0350ec = 0x41230
03503c 7844       add    r0, pc
03503e e7f719fe   bl     #0x1cc74
035042 2b4b       ldr    r3, [pc, #0xac]    ; @0350f0 = 0xfffff448
035044 051c       adds   r5, r0, #0
035046 2d20       movs   r0, #0x2d
035048 4443       muls   r4, r0, r4
03504a f358       ldr    r3, [r6, r3]
03504c e018       adds   r0, r4, r3
03504e e7f711fe   bl     #0x1cc74
035052 291c       adds   r1, r5, #0
035054 021c       adds   r2, r0, #0
035056 0ba8       add    r0, sp, #0x2c
035058 e5f76cee   blx    #0x1ad34
03505c 0121       movs   r1, #1
03505e 4942       rsbs   r1, r1, #0
035060 0423       movs   r3, #4
035062 0091       str    r1, [sp]
035064 0193       str    r3, [sp, #4]
035066 0020       movs   r0, #0
035068 0baa       add    r2, sp, #0x2c
03506a 1ae6       b      #0x34ca2
03506c 089c       ldr    r4, [sp, #0x20]
03506e 2b9a       ldr    r2, [sp, #0xac]
035070 2368       ldr    r3, [r4]
035072 9a42       cmp    r2, r3
035074 01d0       beq    #0x3507a
035076 e5f764ee   blx    #0x1ad40
03507a 2db0       add    sp, #0xb4
03507c f0bd       pop    {r4, r5, r6, r7, pc}
03507e c046       mov    r8, r8
; stopped at 035080
