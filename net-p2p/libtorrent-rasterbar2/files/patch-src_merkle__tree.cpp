--- src/merkle_tree.cpp.orig
+++ src/merkle_tree.cpp
@@ -165,10 +165,12 @@
 			TORRENT_ASSERT(end_piece <= int(size()));
 
 			// if the mask covers all pieces, and nothing below that layer, go
-			// straight to piece_layer mode and validate
+			// straight to piece_layer mode and validate. Nodes above the piece
+			// layer and its padding may be set too.
+			int const below_piece_layer = std::min(merkle_get_first_child(first_piece), mask_size);
 			if ((first_piece < mask_size) && (end_piece <= mask_size)
 				&& std::all_of(mask.begin() + first_piece, mask.begin() + end_piece, identity())
-				&& std::all_of(mask.begin() + end_piece, mask.begin() + mask_size, std::logical_not<>()))
+				&& std::all_of(mask.begin() + below_piece_layer, mask.begin() + mask_size, std::logical_not<>()))
 			{
 				// the index in t that points to first_piece
 				auto const piece_index = std::count_if(mask.begin(), mask.begin() + first_piece, identity());
