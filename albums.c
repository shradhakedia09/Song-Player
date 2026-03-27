#include "albums.h"
#include "utils.h"
#include "songs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// SAVING AND LAODING ALBUM FROM FILE

int save_albums_to_file(album_info *head, const char *filename)
{
    FILE *f = fopen(filename, "w");
    if (f == NULL)
    {
        return 1;
    }
    album_info *node = head;
    while (node != NULL)
    {
        fprintf(f, "# Album\n");
        fprintf(f, "%s\n", node->album_name ? node->album_name : "");
        songs_in_album *song_node = node->song_head;
        while (song_node != NULL)
        {
            fprintf(f, "%s\n", song_node->song_name ? song_node->song_name : "");
            song_node = song_node->next_song;
        }
        fprintf(f, "END\n\n");
        node = node->next_album;
    }
    fclose(f);
    return 0;
}

void load_albums_from_file(album_info **head_out, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        return;
    }
    char line[1024];
    album_info *current = NULL;
    while (fgets(line, sizeof(line), file))
    {
        trim(line);
        if (line[0] == '\0')
        {
            continue;
        }
        if (strcmp(line, "# Album") == 0)
        {
            if (!fgets(line, sizeof(line), file))
            {
                break;
            }
            trim(line);
            album_info *a = (album_info *)malloc(sizeof(album_info));
            if (a == NULL)
            {
                perror("Malloc");
                fclose(file);
                exit(1);
            }
            a->album_name = str_duplicate(line);
            a->song_head = NULL;
            a->next_album = NULL;
            if (!*head_out)
                *head_out = a;
            else
            {
                album_info *temp = *head_out;
                while (temp->next_album !=NULL)
                    temp = temp->next_album;
                temp->next_album = a;
            }
            current = a;
            while (fgets(line, sizeof(line), file))
            {
                trim(line);
                if (strcmp(line, "END") == 0)
                    break;
                if (line[0] == '\0')
                    continue;
                songs_in_album *s = (songs_in_album *)malloc(sizeof(songs_in_album));
                if (s==NULL)
                {
                    perror("malloc");
                    fclose(file);
                    exit(1);
                }
                s->song_name = str_duplicate(line);
                s->next_song = NULL;
                if (!current->song_head)
                    current->song_head = s;
                else
                {
                    songs_in_album *x = current->song_head;
                    while (x->next_song!=NULL)
                        x = x->next_song;
                    x->next_song = s;
                }
            }
        }
    }
    fclose(file);
}

// ALBUM OPERATIONS:

// ADDING NEW ALBUM
void add_new_album(component *ctx)
{
    if (ctx == NULL)
        return;
    char name[256];
    if (!read_line("Enter new album name: ", name, sizeof(name)))
        return;
    trim(name);
    if (strlen(name) == 0)
    {
        printf("Empty name.\n");
        return;
    }
    album_info *a = (album_info *)malloc(sizeof(album_info));
    if (a==NULL)
    {
        perror("Malloc");
        exit(1);
    }
    a->album_name = str_duplicate(name);
    a->song_head = NULL;
    a->next_album = NULL;
    if (ctx->albums==NULL)
        ctx->albums = a;
    else
    {
        album_info *t = ctx->albums;
        while (t->next_album!=NULL)
            t = t->next_album;
        t->next_album = a;
    }
    if (save_albums_to_file(ctx->albums, "albums.txt") == 0)
        printf("Album added and autosaved.\n");
    else
        printf("Warning: failed to save albums.\n");
    log_command("Added album");

}

// LISITNG ALBUMS
void list_albums(album_info *head)
{
    if (!head)
    {
        printf("(No albums)\n");
        return;
    }
    int i = 1;
    album_info *a = head;
    while (a)
    {
        printf("%d) %s\n", i, a->album_name);
        a = a->next_album;
        i++;
    }
}

// IMPLEMENTING ID FUNDA
album_info *get_album_by_index(album_info *head, int idx)
{
    if (!head || idx <= 0)
        return NULL;
    int i = 1;
    album_info *a = head;
    while (a)
    {
        if (i == idx)
            return a;
        a = a->next_album;
        i++;
    }
    return NULL;
}

// VIEWING SONGS OF AN ALBUM
void view_songs_of_album(component *ctx)
{
    if (!ctx || !ctx->albums)
    {
        printf("No albums.\n");
        return;
    }
    list_albums(ctx->albums);
    char buf[64];
    if (!read_line("Enter album serial number: ", buf, sizeof(buf)))
        return;
    int idx = 0;
    if (sscanf(buf, "%d", &idx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    album_info *a = get_album_by_index(ctx->albums, idx);
    if (!a)
    {
        printf("Invalid album index.\n");
        return;
    }
    songs_in_album *s = a->song_head;
    if (!s)
    {
        printf("(No songs in this album)\n");
        return;
    }
    int i = 1;
    while (s)
    {
        printf("%d) %s\n", i, s->song_name);
        s = s->next_song;
        i++;
    }
}

// ADDING SONG FROM LIBRARY
void add_song_to_album_from_library(component *ctx)
{
    if (!ctx || !ctx->albums)
    {
        printf("No albums exist.\n");
        return;
    }
    if (!ctx->library)
    {
        printf("Library empty.\n");
        return;
    }
    list_albums(ctx->albums);
    char buf[64];
    if (!read_line("Enter album serial number: ", buf, sizeof(buf)))
        return;
    int aidx = 0;
    if (sscanf(buf, "%d", &aidx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    album_info *a = get_album_by_index(ctx->albums, aidx);
    if (!a)
    {
        printf("Invalid album index.\n");
        return;
    }
    list_songs_library(ctx->library);
    if (!read_line("Enter library song serial number to add: ", buf, sizeof(buf)))
        return;
    int sidx = 0;
    if (sscanf(buf, "%d", &sidx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    songs_in_album *libsong = get_library_song_by_index(ctx->library, sidx);
    if (!libsong)
    {
        printf("Invalid song number.\n");
        return;
    }
    songs_in_album *s = (songs_in_album *)malloc(sizeof(songs_in_album));
    if (!s)
    {
        perror("malloc");
        exit(1);
    }
    s->song_name = str_duplicate(libsong->song_name);
    s->next_song = NULL;
    if (!a->song_head)
        a->song_head = s;
    else
    {
        songs_in_album *t = a->song_head;
        while (t->next_song)
            t = t->next_song;
        t->next_song = s;
    }
    if (save_albums_to_file(ctx->albums, "albums.txt") == 0)
        printf("Song added and albums autosaved.\n");
    else
        printf("Warning: failed to save albums.\n");
    log_command("Added song to album");
}

void delete_song_from_album_by_serial(component *ctx)
{
    if (!ctx || !ctx->albums)
    {
        printf("No albums.\n");
        return;
    }
    list_albums(ctx->albums);
    char buf[64];
    if (!read_line("Enter album serial number: ", buf, sizeof(buf)))
        return;
    int aidx = 0;
    if (sscanf(buf, "%d", &aidx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    album_info *a = get_album_by_index(ctx->albums, aidx);
    if (!a)
    {
        printf("Invalid album index.\n");
        return;
    }
    songs_in_album *s = a->song_head;
    if (!s)
    {
        printf("No songs.\n");
        return;
    }
    int i = 1;
    while (s)
    {
        printf("%d) %s\n", i, s->song_name);
        s = s->next_song;
        i++;
    }
    if (!read_line("Enter song serial number to delete: ", buf, sizeof(buf)))
        return;
    int sidx = 0;
    if (sscanf(buf, "%d", &sidx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    songs_in_album *cur = a->song_head, *prev = NULL;
    int j = 1;
    while (cur && j < sidx)
    {
        prev = cur;
        cur = cur->next_song;
        j++;
    }
    if (!cur)
    {
        printf("Invalid song number.\n");
        return;
    }
    if (!prev)
        a->song_head = cur->next_song;
    else
        prev->next_song = cur->next_song;
    free(cur->song_name);
    free(cur);
    if (save_albums_to_file(ctx->albums, "albums.txt") == 0)
        printf("Song deleted and albums autosaved.\n");
    else
        printf("Warning: failed to save albums.\n");
    log_command("Deleted song from album");
}

void delete_album_by_serial(component *ctx)
{
    if (!ctx || !ctx->albums)
    {
        printf("No albums.\n");
        return;
    }
    list_albums(ctx->albums);
    char buf[64];
    if (!read_line("Enter album serial number to delete: ", buf, sizeof(buf)))
        return;
    int aidx = 0;
    if (sscanf(buf, "%d", &aidx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    album_info *cur = ctx->albums, *prev = NULL;
    int i = 1;
    while (cur && i < aidx)
    {
        prev = cur;
        cur = cur->next_album;
        i++;
    }
    if (!cur)
    {
        printf("Invalid album number.\n");
        return;
    }
    if (!prev)
        ctx->albums = cur->next_album;
    else
        prev->next_album = cur->next_album;
    songs_in_album *s = cur->song_head;
    while (s)
    {
        songs_in_album *n = s->next_song;
        free(s->song_name);
        free(s);
        s = n;
    }
    free(cur->album_name);
    free(cur);
    if (save_albums_to_file(ctx->albums, "albums.txt") == 0)
        printf("Album deleted and albums autosaved.\n");
    else
        printf("Warning: failed to save albums.\n");
    log_command("Deleted album");
}

void free_all_albums(album_info *head)
{
    album_info *a = head;
    while (a)
    {
        album_info *na = a->next_album;
        songs_in_album *s = a->song_head;
        while (s)
        {
            songs_in_album *ns = s->next_song;
            free(s->song_name);
            free(s);
            s = ns;
        }
        free(a->album_name);
        free(a);
        a = na;
    }
}
