#ifndef SONGS_H
#define SONGS_H

#include "data_structures.h"

songs_in_album *load_songs_library(const char *filename);
void free_songs_library(songs_in_album *head);
void list_songs_library(songs_in_album *head);
songs_in_album *get_library_song_by_index(songs_in_album *head, int idx);

#endif 
