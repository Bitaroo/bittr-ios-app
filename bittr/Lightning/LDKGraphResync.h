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

/// Deletes the `node_metrics` row from the LDK Node SQLite DB at the given path.
/// LDK Node stores this under table "ldk_data" with primary_namespace="",
/// secondary_namespace="", key="node_metrics". Removing it resets
/// latest_rgs_snapshot_timestamp so the next startup does a full RGS sync.
///
/// @param db_path Null-terminated path to ldk_data.sqlite (e.g. Documents/ldk_data.sqlite)
/// @return 0 on success, non-zero on error (e.g. file not found, SQL error)
int delete_ldk_node_metrics(const char *db_path);

#ifdef __cplusplus
}
#endif

#endif /* LDKGraphResync_h */
