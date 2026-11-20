--- src/base/utils/io.cpp.orig	2026-10-18 14:50:01.000000000 -0700
+++ src/base/utils/io.cpp	2026-11-19 20:09:37.953250000 -0800
@@ -147,7 +147,7 @@
     if (!file.open(QIODevice::WriteOnly))
         return nonstd::make_unexpected(file.errorString());
 
-    const int bencodedDataSize = lt::bencode(Utils::IO::FileDeviceOutputIterator {file}, data);
+    const qint64 bencodedDataSize = lt::bencode(Utils::IO::FileDeviceOutputIterator {file}, data);
     if ((file.size() != bencodedDataSize) || !file.flush() || !file.commit())
         return nonstd::make_unexpected(file.errorString());
 
@@ -170,7 +170,7 @@
     if (!file.open())
         return nonstd::make_unexpected(file.errorString());
 
-    const int bencodedDataSize = lt::bencode(Utils::IO::FileDeviceOutputIterator {file}, data);
+    const qint64 bencodedDataSize = lt::bencode(Utils::IO::FileDeviceOutputIterator {file}, data);
     if ((file.size() != bencodedDataSize) || !file.flush())
         return nonstd::make_unexpected(file.errorString());
 
