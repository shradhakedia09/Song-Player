#ifndef ALBUMS_H
#define ALBUMS_H

#include "data_structures.h"

/* Album operations & save/load -- context-based signatures */
int save_albums_to_file(album_info *head, const char *filename);
void load_albums_from_file(album_info **head_out, const char *filename);

void add_new_album(component *ctx);
void list_albums(album_info *head);
album_info *get_album_by_index(album_info *head, int idx);
void view_songs_of_album(component *ctx);
void add_song_to_album_from_library(component *ctx);
void delete_song_from_album_by_serial(component *ctx);
void delete_album_by_serial(component *ctx);
void free_all_albums(album_info *head);

#endif /* ALBUMS_H */
