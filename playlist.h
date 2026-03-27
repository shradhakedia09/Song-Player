#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "data_structures.h"

/* Playlist operations using AppContext */
playlist *create_playlist(const char *name);
playlist_item *create_pl_item_song(songs_in_album *song_copy);
playlist_item *create_pl_item_album(album_info *album);
void playlist_append_item(playlist *pl, playlist_item *it);

void add_library_song_to_playlist(component *ctx);
void add_album_to_playlist(component *ctx);
void print_playlist(playlist *pl);

void play_next(playlist *pl);
void play_prev(playlist *pl);
void remove_playlist_item_by_index(component *ctx);
void free_playlist(playlist *pl);

int save_playlist_to_file(playlist *pl, const char *filename);
playlist *load_playlist_from_file(const char *filename, album_info *albums, songs_in_album *library);

#endif
