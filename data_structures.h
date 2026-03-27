#ifndef TYPES_H
#define TYPES_H

/* Shared types for the modular C-Unplugged program (context-based) */

typedef struct songs_in_album {
    char *song_name;                 /* "Title, Artist" */
    struct songs_in_album *next_song;
} songs_in_album;

typedef struct album_info {
    char *album_name;
    songs_in_album *song_head;
    struct album_info *next_album;
} album_info;

typedef enum {
    ITEM_SONG, ITEM_ALBUM
} ItemType;

typedef struct playlist_item {
    ItemType type;
    songs_in_album *song;            /* used if ITEM_SONG (copied node) */
    album_info *album;               /* used if ITEM_ALBUM */
    songs_in_album *album_cur_song;  /* track inside album during playback, NULL = not started */
    struct playlist_item *next;
    struct playlist_item *prev;
} playlist_item;

typedef struct playlist {
    char *name;
    playlist_item *head;    /* circular doubly-linked */
    playlist_item *current;
} playlist;

/* Application context: holds all global/shared data without using extern */
typedef struct AppContext {
    songs_in_album *library; /* songs library loaded from songs.txt */
    album_info *albums;      /* linked list of albums */
    playlist *pl;            /* current playlist (may be NULL) */
} component;

#endif /* TYPES_H */
