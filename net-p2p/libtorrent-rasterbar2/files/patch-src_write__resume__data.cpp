--- src/write_resume_data.cpp.orig
+++ src/write_resume_data.cpp
@@ -69,6 +69,23 @@
 		}
 		return ret;
 	}
+
+	// file-version 2 bit vector: packed, most significant bit first
+	std::string pack_bits(std::vector<bool> const& bits)
+	{
+		std::string ret((bits.size() + 7) / 8, '\0');
+		for (std::size_t i = 0; i < bits.size(); ++i)
+		{
+			if (bits[i])
+				ret[i / 8] = char(ret[i / 8] | (0x80 >> (i % 8)));
+		}
+		return ret;
+	}
+
+	std::string to_string(bitfield const& b)
+	{
+		return {b.data(), std::size_t(b.num_bytes())};
+	}
 }
 
 	entry write_resume_data(add_torrent_params const& atp)
@@ -77,7 +94,7 @@
 
 		using namespace libtorrent::aux; // for write_*_endpoint()
 		ret["file-format"] = "libtorrent resume file";
-		ret["file-version"] = 1;
+		ret["file-version"] = 2;
 		ret["libtorrent-version"] = lt::version_str;
 		ret["allocation"] = atp.storage_mode == storage_mode_allocate
 			? "allocate" : "sparse";
@@ -164,24 +181,14 @@
 				{
 					auto const& verified = atp.verified_leaf_hashes[f];
 					if (!verified.empty())
-					{
-						auto& ret_verified = ret_dict["verified"].string();
-						ret_verified.reserve(verified.size());
-						for (auto const bit : verified)
-							ret_verified.push_back(bit ? '1' : '0');
-					}
+						ret_dict["verified"] = pack_bits(verified);
 				}
 
 				if (f < atp.merkle_tree_mask.end_index())
 				{
 					auto const& mask = atp.merkle_tree_mask[f];
 					if (!mask.empty())
-					{
-						auto& ret_mask = ret_dict["mask"].string();
-						ret_mask.reserve(mask.size());
-						for (auto const bit : mask)
-							ret_mask.push_back(bit ? '1' : '0');
-					}
+						ret_dict["mask"] = pack_bits(mask);
 				}
 			}
 		}
@@ -216,25 +223,13 @@
 		entry::list_type& httpseeds_list = ret["httpseeds"].list();
 		std::copy(atp.http_seeds.begin(), atp.http_seeds.end(), std::back_inserter(httpseeds_list));
 
-		// write have bitmask
-		entry::string_type& pieces = ret["pieces"].string();
-		pieces.resize(aux::numeric_cast<std::size_t>(std::max(
-			atp.have_pieces.size(), atp.verified_pieces.size())));
+		// write have and verified bitmasks (file-version 2: packed bitfields)
+		if (!atp.have_pieces.empty())
+			ret["pieces"] = to_string(atp.have_pieces);
 
-		std::size_t piece(0);
-		for (auto const bit : atp.have_pieces)
-		{
-			pieces[piece] = bit ? 1 : 0;
-			++piece;
-		}
+		if (!atp.verified_pieces.empty() && !atp.verified_pieces.none_set())
+			ret["verified"] = to_string(atp.verified_pieces);
 
-		piece = 0;
-		for (auto const bit : atp.verified_pieces)
-		{
-			pieces[piece] |= bit ? 2 : 0;
-			++piece;
-		}
-
 		// write renamed files
 		if (!atp.renamed_files.empty())
 		{
