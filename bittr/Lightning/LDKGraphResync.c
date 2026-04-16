//
//  LDKGraphResync.c
//  bittr
//
//  Implementation: delete node_metrics from LDK Node's ldk_data table.
//

#include "LDKGraphResync.h"
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

static int table_exists(sqlite3 *db, const char *table_name) {
    sqlite3_stmt *stmt = NULL;
    const char *sql = "SELECT 1 FROM sqlite_master WHERE type='table' AND name=? LIMIT 1;";
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        if (stmt) sqlite3_finalize(stmt);
        return 0;
    }
    sqlite3_bind_text(stmt, 1, table_name, -1, SQLITE_TRANSIENT);
    rc = sqlite3_step(stmt);
    sqlite3_finalize(stmt);
    return rc == SQLITE_ROW;
}

static int delete_metrics_from_table(sqlite3 *db, const char *table_name) {
    sqlite3_stmt *stmt = NULL;
    int rc = SQLITE_OK;
    int saw_table = 0;
    const char *base_sql = "DELETE FROM %s WHERE primary_namespace = '' AND secondary_namespace = '' AND key = ?;";
    char sql[256];

    if (!table_exists(db, table_name)) return SQLITE_DONE;
    saw_table = 1;

    (void)snprintf(sql, sizeof(sql), base_sql, table_name);
    rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        if (stmt) sqlite3_finalize(stmt);
        return rc;
    }

    const char *keys[] = {
        "node_metrics",
        "latest_rgs_snapshot_timestamp",
        "latest_rgs_sync_timestamp",
        "rgs_snapshot_timestamp"
    };
    const int key_count = (int)(sizeof(keys) / sizeof(keys[0]));

    for (int i = 0; i < key_count; i++) {
        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
        sqlite3_bind_text(stmt, 1, keys[i], -1, SQLITE_TRANSIENT);
        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            return rc;
        }
    }

    sqlite3_finalize(stmt);
    return saw_table ? SQLITE_OK : SQLITE_DONE;
}

int delete_ldk_node_metrics(const char *db_path) {
    if (!db_path) return -1;

    sqlite3 *db = NULL;
    int rc = sqlite3_open(db_path, &db);
    if (rc != SQLITE_OK) {
        if (db) sqlite3_close(db);
        return rc;
    }

    int rc_ldk_data = delete_metrics_from_table(db, "ldk_data");
    if (rc_ldk_data != SQLITE_OK && rc_ldk_data != SQLITE_DONE) {
        sqlite3_close(db);
        return rc_ldk_data;
    }

    int rc_ldk_node_data = delete_metrics_from_table(db, "ldk_node_data");
    if (rc_ldk_node_data != SQLITE_OK && rc_ldk_node_data != SQLITE_DONE) {
        sqlite3_close(db);
        return rc_ldk_node_data;
    }

    if (rc_ldk_data == SQLITE_DONE && rc_ldk_node_data == SQLITE_DONE) {
        sqlite3_close(db);
        return SQLITE_ERROR;
    }

    sqlite3_close(db);
    return SQLITE_OK;
}
