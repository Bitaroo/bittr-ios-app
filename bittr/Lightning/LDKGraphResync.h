//
//  LDKGraphResync.h
//  bittr
//
//  Deletes the node_metrics key from LDK Node's SQLite store so that on next
//  start the node will do a full RGS (Rapid Gossip Sync) resync, fixing
//  routing issues when the graph is incomplete (e.g. LDK issue #615).
//

#ifndef LDKGraphResync_h
#define LDKGraphResync_h

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Deletes RGS/node metric persistence rows from the LDK Node SQLite DB at the
/// given path. Supports both older and newer table/key naming variants.
///
/// @param db_path Null-terminated path to the node SQLite DB
/// @return 0 on success, non-zero on error (e.g. file not found, SQL error)
int delete_ldk_node_metrics(const char *db_path);

#ifdef __cplusplus
}
#endif

#endif /* LDKGraphResync_h */
