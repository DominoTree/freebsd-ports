--- src/bdecode.cpp.orig
+++ src/bdecode.cpp
@@ -122,9 +122,9 @@
 
 	// diff between current and next item offset
 	// should only be called for non last item in array
-	int token_source_span(bdecode_token const& t)
+	std::ptrdiff_t token_source_span(bdecode_token const& t)
 	{
-		return (&t)[1].offset - t.offset;
+		return std::ptrdiff_t((&t)[1].offset) - std::ptrdiff_t(t.offset);
 	}
 
 } // anonymous namespace
@@ -369,12 +369,12 @@
 
 						int const v2 = k2 + tokens[k2].next_item;
 
-						int const k1_start = tokens[k1].offset + tokens[k1].start_offset();
-						int const k1_len = tokens[v1].offset - k1_start;
-						int const k2_start = tokens[k2].offset + tokens[k2].start_offset();
-						int const k2_len = tokens[v2].offset - k2_start;
+						std::ptrdiff_t const k1_start = std::ptrdiff_t(tokens[k1].offset) + tokens[k1].start_offset();
+						std::ptrdiff_t const k1_len = std::ptrdiff_t(tokens[v1].offset) - k1_start;
+						std::ptrdiff_t const k2_start = std::ptrdiff_t(tokens[k2].offset) + tokens[k2].start_offset();
+						std::ptrdiff_t const k2_len = std::ptrdiff_t(tokens[v2].offset) - k2_start;
 
-						int const min_len = std::min(k1_len, k2_len);
+						std::ptrdiff_t const min_len = std::min(k1_len, k2_len);
 
 						int cmp = std::memcmp(m_buffer + k1_start, m_buffer + k2_start, std::size_t(min_len));
 						if (cmp > 0 || (cmp == 0 && k1_len > k2_len))
@@ -425,7 +425,7 @@
 		TORRENT_ASSERT_PRECOND(m_token_idx != -1);
 		if (m_token_idx == -1) return -1;
 		bdecode_token const& t = m_root_tokens[m_token_idx];
-		return t.offset;
+		return std::ptrdiff_t(t.offset);
 	}
 
 	bdecode_node bdecode_node::list_at(int i) const
@@ -620,7 +620,7 @@
 			bdecode_token const& t = tokens[token];
 			TORRENT_ASSERT(t.type == bdecode_token::string
 				|| t.type == bdecode_token::long_string);
-			int const size = token_source_span(t) - t.start_offset();
+			int const size = int(token_source_span(t) - t.start_offset());
 			if (int(key.size()) == size
 				&& std::equal(key.data(), key.data() + size, m_buffer
 					+ t.offset + t.start_offset()))
@@ -695,7 +695,7 @@
 	{
 		TORRENT_ASSERT(type() == int_t);
 		bdecode_token const& t = m_root_tokens[m_token_idx];
-		int const size = token_source_span(t);
+		int const size = int(token_source_span(t));
 		TORRENT_ASSERT(t.type == bdecode_token::integer);
 
 		// +1 is to skip the 'i'
@@ -729,7 +729,7 @@
 		bdecode_token const& t = m_root_tokens[m_token_idx];
 		TORRENT_ASSERT(t.type == bdecode_token::string
 			|| t.type == bdecode_token::long_string);
-		return t.offset + t.start_offset();
+		return std::ptrdiff_t(t.offset) + t.start_offset();
 	}
 
 	char const* bdecode_node::string_ptr() const
@@ -747,7 +747,7 @@
 		bdecode_token const& t = m_root_tokens[m_token_idx];
 		TORRENT_ASSERT(t.type == bdecode_token::string
 			|| t.type == bdecode_token::long_string);
-		return token_source_span(t) - t.start_offset();
+		return int(token_source_span(t) - t.start_offset());
 	}
 
 	void bdecode_node::reserve(int tokens)
