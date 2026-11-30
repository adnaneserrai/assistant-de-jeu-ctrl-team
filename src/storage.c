#include <storage.h>
#include <sqlite3.h>
#include <stdio.h>
#include <string.h>

static bool initTables(sqlite3 *db) {
    const char *sql =
        "PRAGMA foreign_keys = ON;"
        "CREATE TABLE IF NOT EXISTS games ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  saved_at TEXT NOT NULL DEFAULT (strftime('%Y-%m-%d %H:%M:%S', 'now', 'localtime')),"
        "  num_players INTEGER NOT NULL,"
        "  start_score INTEGER NOT NULL,"
        "  entry_min_active INTEGER NOT NULL,"
        "  entry_min_value INTEGER NOT NULL,"
        "  entry_max_active INTEGER NOT NULL,"
        "  entry_max_value INTEGER NOT NULL,"
        "  score_min_active INTEGER NOT NULL,"
        "  score_min_value INTEGER NOT NULL,"
        "  score_max_active INTEGER NOT NULL,"
        "  score_max_value INTEGER NOT NULL,"
        "  on_overflow INTEGER NOT NULL,"
        "  target_active INTEGER NOT NULL,"
        "  target_value INTEGER NOT NULL,"
        "  elim_threshold_active INTEGER NOT NULL,"
        "  elim_threshold_value INTEGER NOT NULL,"
        "  num_rounds_active INTEGER NOT NULL,"
        "  num_rounds_value INTEGER NOT NULL,"
        "  higher_wins INTEGER NOT NULL,"
        "  num_categories INTEGER NOT NULL"
        ");"
        "CREATE TABLE IF NOT EXISTS players ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  game_id INTEGER NOT NULL,"
        "  position INTEGER NOT NULL,"
        "  name TEXT NOT NULL,"
        "  score INTEGER NOT NULL,"
        "  eliminated INTEGER NOT NULL,"
        "  FOREIGN KEY(game_id) REFERENCES games(id) ON DELETE CASCADE"
        ");"
        "CREATE TABLE IF NOT EXISTS entries ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  game_id INTEGER NOT NULL,"
        "  seq INTEGER NOT NULL,"
        "  player_index INTEGER NOT NULL,"
        "  value INTEGER NOT NULL,"
        "  previous_score INTEGER NOT NULL,"
        "  previous_eliminated INTEGER NOT NULL,"
        "  FOREIGN KEY(game_id) REFERENCES games(id) ON DELETE CASCADE"
        ");";

    return sqlite3_exec(db, sql, NULL, NULL, NULL) == SQLITE_OK;
}

bool saveGame(const char *db_file, const Game *p) {
    if (db_file == NULL || db_file[0] == '\0' || p == NULL) {
        return false;
    }
    if (p->num_players < 0 || p->num_players > MAX_PLAYERS ||
        p->history.count < 0 || p->history.count > MAX_ENTRIES) {
        return false;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open(db_file, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    if (!initTables(db) ||
        sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    const char *sql_game =
        "INSERT INTO games ("
        "  num_players, start_score,"
        "  entry_min_active, entry_min_value,"
        "  entry_max_active, entry_max_value,"
        "  score_min_active, score_min_value,"
        "  score_max_active, score_max_value,"
        "  on_overflow,"
        "  target_active, target_value,"
        "  elim_threshold_active, elim_threshold_value,"
        "  num_rounds_active, num_rounds_value,"
        "  higher_wins, num_categories"
        ") VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql_game, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    const Rule *r = &p->rule;
    sqlite3_bind_int(stmt, 1, p->num_players);
    sqlite3_bind_int(stmt, 2, r->start_score);
    sqlite3_bind_int(stmt, 3, r->entry_min.active ? 1 : 0);
    sqlite3_bind_int(stmt, 4, r->entry_min.value);
    sqlite3_bind_int(stmt, 5, r->entry_max.active ? 1 : 0);
    sqlite3_bind_int(stmt, 6, r->entry_max.value);
    sqlite3_bind_int(stmt, 7, r->score_min.active ? 1 : 0);
    sqlite3_bind_int(stmt, 8, r->score_min.value);
    sqlite3_bind_int(stmt, 9, r->score_max.active ? 1 : 0);
    sqlite3_bind_int(stmt, 10, r->score_max.value);
    sqlite3_bind_int(stmt, 11, (int)r->on_overflow);
    sqlite3_bind_int(stmt, 12, r->target.active ? 1 : 0);
    sqlite3_bind_int(stmt, 13, r->target.value);
    sqlite3_bind_int(stmt, 14, r->elimination_threshold.active ? 1 : 0);
    sqlite3_bind_int(stmt, 15, r->elimination_threshold.value);
    sqlite3_bind_int(stmt, 16, r->num_rounds.active ? 1 : 0);
    sqlite3_bind_int(stmt, 17, r->num_rounds.value);
    sqlite3_bind_int(stmt, 18, r->higher_wins ? 1 : 0);
    sqlite3_bind_int(stmt, 19, r->num_categories);

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    if (!ok) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    sqlite3_int64 game_id = sqlite3_last_insert_rowid(db);

    const char *sql_player =
        "INSERT INTO players (game_id, position, name, score, eliminated) "
        "VALUES (?, ?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql_player, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    for (int i = 0; i < p->num_players; i++) {
        sqlite3_reset(stmt);
        sqlite3_bind_int64(stmt, 1, game_id);
        sqlite3_bind_int(stmt, 2, i);
        sqlite3_bind_text(stmt, 3, p->players[i].name, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, p->players[i].score);
        sqlite3_bind_int(stmt, 5, p->players[i].eliminated ? 1 : 0);
        if (sqlite3_step(stmt) != SQLITE_DONE) {
            ok = false;
            break;
        }
    }
    sqlite3_finalize(stmt);
    if (!ok) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    const char *sql_entry =
        "INSERT INTO entries (game_id, seq, player_index, value, previous_score, previous_eliminated) "
        "VALUES (?, ?, ?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql_entry, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    for (int i = 0; i < p->history.count; i++) {
        const Entry *s = &p->history.entries[i];
        sqlite3_reset(stmt);
        sqlite3_bind_int64(stmt, 1, game_id);
        sqlite3_bind_int(stmt, 2, i);
        sqlite3_bind_int(stmt, 3, s->player_index);
        sqlite3_bind_int(stmt, 4, s->value);
        sqlite3_bind_int(stmt, 5, s->previous_score);
        sqlite3_bind_int(stmt, 6, s->previous_eliminated ? 1 : 0);
        if (sqlite3_step(stmt) != SQLITE_DONE) {
            ok = false;
            break;
        }
    }
    sqlite3_finalize(stmt);

    if (!ok || sqlite3_exec(db, "COMMIT;", NULL, NULL, NULL) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
        sqlite3_close(db);
        return false;
    }

    sqlite3_close(db);
    return true;
}

bool loadGame(const char *db_file, int game_id, Game *p) {
    if (db_file == NULL || db_file[0] == '\0' || p == NULL || game_id <= 0) {
        return false;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open_v2(db_file, &db, SQLITE_OPEN_READONLY, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    const char *sql_game =
        "SELECT num_players, start_score,"
        "  entry_min_active, entry_min_value,"
        "  entry_max_active, entry_max_value,"
        "  score_min_active, score_min_value,"
        "  score_max_active, score_max_value,"
        "  on_overflow,"
        "  target_active, target_value,"
        "  elim_threshold_active, elim_threshold_value,"
        "  num_rounds_active, num_rounds_value,"
        "  higher_wins, num_categories "
        "FROM games WHERE id = ?;";

    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql_game, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, game_id);
    if (sqlite3_step(stmt) != SQLITE_ROW) {
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    memset(p, 0, sizeof(*p));
    p->num_players = sqlite3_column_int(stmt, 0);
    if (p->num_players < 0 || p->num_players > MAX_PLAYERS) {
        sqlite3_finalize(stmt);
        sqlite3_close(db);
        return false;
    }

    p->rule.start_score                  = sqlite3_column_int(stmt, 1);
    p->rule.entry_min.active             = sqlite3_column_int(stmt, 2) != 0;
    p->rule.entry_min.value              = sqlite3_column_int(stmt, 3);
    p->rule.entry_max.active             = sqlite3_column_int(stmt, 4) != 0;
    p->rule.entry_max.value              = sqlite3_column_int(stmt, 5);
    p->rule.score_min.active             = sqlite3_column_int(stmt, 6) != 0;
    p->rule.score_min.value              = sqlite3_column_int(stmt, 7);
    p->rule.score_max.active             = sqlite3_column_int(stmt, 8) != 0;
    p->rule.score_max.value              = sqlite3_column_int(stmt, 9);
    p->rule.on_overflow                  = (Overflow)sqlite3_column_int(stmt, 10);
    p->rule.target.active                = sqlite3_column_int(stmt, 11) != 0;
    p->rule.target.value                 = sqlite3_column_int(stmt, 12);
    p->rule.elimination_threshold.active = sqlite3_column_int(stmt, 13) != 0;
    p->rule.elimination_threshold.value  = sqlite3_column_int(stmt, 14);
    p->rule.num_rounds.active            = sqlite3_column_int(stmt, 15) != 0;
    p->rule.num_rounds.value             = sqlite3_column_int(stmt, 16);
    p->rule.higher_wins                  = sqlite3_column_int(stmt, 17) != 0;
    p->rule.num_categories               = sqlite3_column_int(stmt, 18);
    sqlite3_finalize(stmt);

    const char *sql_players =
        "SELECT position, name, score, eliminated FROM players "
        "WHERE game_id = ? ORDER BY position ASC;";
    if (sqlite3_prepare_v2(db, sql_players, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, game_id);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int idx = sqlite3_column_int(stmt, 0);
        if (idx >= 0 && idx < MAX_PLAYERS) {
            const unsigned char *name = sqlite3_column_text(stmt, 1);
            snprintf(p->players[idx].name, NAME_SIZE, "%s", name ? (const char *)name : "");
            p->players[idx].score = sqlite3_column_int(stmt, 2);
            p->players[idx].eliminated = sqlite3_column_int(stmt, 3) != 0;
        }
    }
    sqlite3_finalize(stmt);

    const char *sql_entries =
        "SELECT player_index, value, previous_score, previous_eliminated FROM entries "
        "WHERE game_id = ? ORDER BY seq ASC;";
    if (sqlite3_prepare_v2(db, sql_entries, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_int(stmt, 1, game_id);
    int num_entries = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && num_entries < MAX_ENTRIES) {
        Entry *s = &p->history.entries[num_entries++];
        s->player_index        = sqlite3_column_int(stmt, 0);
        s->value               = sqlite3_column_int(stmt, 1);
        s->previous_score      = sqlite3_column_int(stmt, 2);
        s->previous_eliminated = sqlite3_column_int(stmt, 3) != 0;
    }
    p->history.count = num_entries;
    sqlite3_finalize(stmt);

    sqlite3_close(db);
    return true;
}

int listGames(const char *db_file, GameSummary games[], int max) {
    if (db_file == NULL || db_file[0] == '\0' || games == NULL || max < 0) {
        return -1;
    }
    if (max == 0) {
        return 0;
    }

    sqlite3 *db = NULL;
    if (sqlite3_open(db_file, &db) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    if (!initTables(db)) {
        sqlite3_close(db);
        return -1;
    }

    const char *sql =
        "SELECT id, saved_at, num_players FROM games ORDER BY id ASC LIMIT ?;";
    sqlite3_stmt *stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_int(stmt, 1, max);
    int count = 0;
    while (sqlite3_step(stmt) == SQLITE_ROW && count < max) {
        games[count].id = sqlite3_column_int(stmt, 0);
        const unsigned char *date = sqlite3_column_text(stmt, 1);
        snprintf(games[count].date, sizeof(games[count].date), "%s",
                 date ? (const char *)date : "");
        games[count].num_players = sqlite3_column_int(stmt, 2);
        count++;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return count;
}
