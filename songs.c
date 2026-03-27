#include "songs.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Format: "Song Title, Artist" per line */
songs_in_album *load_songs_library(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        printf("Warning: %s not found. Create songs.txt with lines like: Title, Artist\n", filename);
        return NULL;
    }
    songs_in_album *head = NULL, *tail = NULL;
    char line[1024];
    while (fgets(line, sizeof(line), f))
    {
        trim(line);
        if (line[0] == '\0')
            continue;
        songs_in_album *s = (songs_in_album *)malloc(sizeof(songs_in_album));
        if (!s)
        {
            perror("malloc");
            fclose(f);
            exit(1);
        }
        s->song_name = str_duplicate(line);
        s->next_song = NULL;
        if (!head)
            head = tail = s;
        else
        {
            tail->next_song = s;
            tail = s;
        }
    }
    fclose(f);
    return head;
}

void free_songs_library(songs_in_album *head)
{
    songs_in_album *s = head;
    while (s)
    {
        songs_in_album *n = s->next_song;
        free(s->song_name);
        free(s);
        s = n;
    }
}

void list_songs_library(songs_in_album *head)
{
    if (!head)
    {
        printf("(Library empty)\n");
        return;
    }
    int i = 1;
    songs_in_album *s = head;
    while (s)
    {
        printf("%d) %s\n", i, s->song_name);
        s = s->next_song;
        i++;
    }
}

songs_in_album *get_library_song_by_index(songs_in_album *head, int idx)
{
    if (!head || idx <= 0)
        return NULL;
    int i = 1;
    songs_in_album *s = head;
    while (s)
    {
        if (i == idx)
            return s;
        s = s->next_song;
        i++;
    }
    return NULL;
}
