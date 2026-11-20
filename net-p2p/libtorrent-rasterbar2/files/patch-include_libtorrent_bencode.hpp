--- include/libtorrent/bencode.hpp.orig
+++ include/libtorrent/bencode.hpp
@@ -138,9 +138,9 @@
 	}
 
 	template<class OutIt>
-	int bencode_recursive(OutIt& out, const entry& e)
+	std::int64_t bencode_recursive(OutIt& out, const entry& e)
 	{
-		int ret = 0;
+		std::int64_t ret = 0;
 		switch(e.type())
 		{
 		case entry::int_t:
@@ -152,7 +152,8 @@
 		case entry::string_t:
 			ret += write_integer(out, e.string().length());
 			write_char(out, ':');
-			ret += write_string(e.string(), out);
+			write_string(e.string(), out);
+			ret += std::int64_t(e.string().size());
 			ret += 1;
 			break;
 		case entry::list_t:
@@ -169,7 +170,8 @@
 				// write key
 				ret += write_integer(out, i.first.length());
 				write_char(out, ':');
-				ret += write_string(i.first, out);
+				write_string(i.first, out);
+				ret += std::int64_t(i.first.size());
 				// write value
 				ret += bencode_recursive(out, i.second);
 				ret += 1;
@@ -179,7 +181,7 @@
 			break;
 		case entry::preformatted_t:
 			std::copy(e.preformatted().begin(), e.preformatted().end(), out);
-			ret += static_cast<int>(e.preformatted().size());
+			ret += std::int64_t(e.preformatted().size());
 			break;
 		case entry::undefined_t:
 
@@ -371,7 +373,7 @@
 	// .. _OutputIterator:  https://en.cppreference.com/w/cpp/named_req/OutputIterator
 	// .. _ostream_iterator: https://en.cppreference.com/w/cpp/iterator/ostream_iterator
 	// .. _back_insert_iterator: https://en.cppreference.com/w/cpp/iterator/back_insert_iterator
-	template<class OutIt> int bencode(OutIt out, const entry& e)
+	template<class OutIt> std::int64_t bencode(OutIt out, const entry& e)
 	{
 		return aux::bencode_recursive(out, e);
 	}
