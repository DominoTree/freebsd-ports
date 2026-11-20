--- include/libtorrent/bdecode.hpp.orig
+++ include/libtorrent/bdecode.hpp
@@ -178,14 +178,20 @@
 
 	enum limits_t
 	{
-		max_offset = (1 << 29) - 1,
 		max_next_item = (1 << 29) - 1,
 		short_string_max_header = (1 << 3) - 1 + 2,
 		long_string_max_header = 8 + (1 << 3) - 1 + 2
 	};
+
+	// offset is a 48 bit field (see below). This lifts the former 512 MiB
+	// (2^29) ceiling on the size of a bencoded buffer, which v2 torrents can
+	// exceed via the merkle trees stored in resume data. next_item is a
+	// relative token index rather than a byte offset, so it is left at 29
+	// bits; the token count is bounded by int.
+	static constexpr std::int64_t max_offset = (std::int64_t(1) << 48) - 1;
 
 	bdecode_token(std::ptrdiff_t off, bdecode_token::type_t t)
-		: offset(std::uint32_t(off))
+		: offset(std::uint64_t(off))
 		, type(t)
 		, next_item(0)
 		, header(0)
@@ -199,7 +205,7 @@
 
 	bdecode_token(std::ptrdiff_t const off, std::uint32_t const next
 		, bdecode_token::type_t const t, std::uint32_t const header_size = 0)
-		: offset(std::uint32_t(off))
+		: offset(std::uint64_t(off))
 		, type(t == string && header_size > aux::bdecode_token::short_string_max_header ? long_string : t)
 		, next_item(next)
 		, header(type == string ? std::uint32_t(header_size - 2)
@@ -228,10 +234,10 @@
 	}
 
 	// offset into the bdecoded buffer where this node is
-	std::uint32_t offset:29;
+	std::uint64_t offset:48;
 
 	// one of type_t enums
-	std::uint32_t type:3;
+	std::uint64_t type:3;
 
 	// if this node is a member of a list, 'next_item' is the number of nodes
 	// to jump forward in th node array to get to the next item in the list.
