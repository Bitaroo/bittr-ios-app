//
//  LDKGraphResync.c
//  bittr
//
//  Implementation: delete node_metrics from LDK Node's ldk_data table.
//

#include "LDKGraphResync.h"
#include <sqlite3.h>
#include <string.h>

int delete_ldk_node_metrics(const char *db_path) {
    if (!db_path) return -1;

    sqlite3 *db = NULL;
    int rc = sqlite3_open(db_path, &db);
    if (rc != SQLITE_OK) return rc;

    const char *sql = "DELETE FROM ldk_data WHERE primary_namespace = '' AND secondary_namespace = '' AND key = 'node_metrics';";
    char *err = NULL;
    rc = sqlite3_exec(db, sql, NULL, NULL, &err);
    if (err) {
        sqlite3_free(err);
    }
    sqlite3_close(db);
    return rc;
}
