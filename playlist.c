#include "playlist.h"
#include "utils.h"
#include "songs.h"
#include "albums.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

playlist *create_playlist(const char *name)
{
    playlist *p = (playlist *)malloc(sizeof(playlist));
    if (!p)
    {
        perror("malloc");
        exit(1);
    }
    p->name = str_duplicate(name ? name : "playlist");
    p->head = NULL;
    p->current = NULL;
    return p;
}

playlist_item *create_pl_item_song(songs_in_album *song_copy)
{
    playlist_item *pi = (playlist_item *)malloc(sizeof(playlist_item));
    if (!pi)
    {
        perror("malloc");
        exit(1);
    }
    pi->type = ITEM_SONG;
    pi->song = song_copy;
    pi->album = NULL;
    pi->album_cur_song = NULL;
    pi->next = pi->prev = NULL;
    return pi;
}

playlist_item *create_pl_item_album(album_info *album)
{
    playlist_item *pi = (playlist_item *)malloc(sizeof(playlist_item));
    if (!pi)
    {
        perror("malloc");
        exit(1);
    }
    pi->type = ITEM_ALBUM;
    pi->song = NULL;
    pi->album = album;
    pi->album_cur_song = NULL;
    pi->next = pi->prev = NULL;
    return pi;
}

void playlist_append_item(playlist *pl, playlist_item *it)
{
    if (!pl || !it)
        return;
    if (!pl->head)
    {
        pl->head = it;
        it->next = it->prev = it;
        pl->current = it;
        return;
    }
    playlist_item *tail = pl->head->prev;
    tail->next = it;
    it->prev = tail;
    it->next = pl->head;
    pl->head->prev = it;
}

void add_library_song_to_playlist(component *ctx)
{
    if (!ctx)
        return;
    if (!ctx->library)
    {
        printf("Library empty.\n");
        return;
    }
    if (!ctx->pl)
    {
        char buf[8];
        if (!read_line("No current playlist. Create one now? (y/n): ", buf, sizeof(buf)))
            return;
        if (!(buf[0] == 'y' || buf[0] == 'Y'))
            return;
        char name[128];
        if (!read_line("Enter playlist name: ", name, sizeof(name)))
            return;
        ctx->pl = create_playlist(name);
    }
    list_songs_library(ctx->library);
    char buf[64];
    if (!read_line("Enter library song serial number to add to playlist: ", buf, sizeof(buf)))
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
    songs_in_album *copy = (songs_in_album *)malloc(sizeof(songs_in_album));
    if (!copy)
    {
        perror("malloc");
        exit(1);
    }
    copy->song_name = str_duplicate(libsong->song_name);
    copy->next_song = NULL;
    playlist_item *it = create_pl_item_song(copy);
    playlist_append_item(ctx->pl, it);
    printf("Added \"%s\" to playlist \"%s\".\n", copy->song_name, ctx->pl->name);
    log_command("Added library song to playlist");
}

void add_album_to_playlist(component *ctx)
{
    if (!ctx)
        return;
    if (!ctx->albums)
    {
        printf("No albums.\n");
        return;
    }
    if (!ctx->pl)
    {
        char buf[8];
        if (!read_line("No current playlist. Create one now? (y/n): ", buf, sizeof(buf)))
            return;
        if (!(buf[0] == 'y' || buf[0] == 'Y'))
            return;
        char name[128];
        if (!read_line("Enter playlist name: ", name, sizeof(name)))
            return;
        ctx->pl = create_playlist(name);
    }
    list_albums(ctx->albums);
    char buf[64];
    if (!read_line("Enter album serial number to add: ", buf, sizeof(buf)))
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
    playlist_item *it = create_pl_item_album(a);
    playlist_append_item(ctx->pl, it);
    printf("Added album \"%s\" to playlist \"%s\".\n", a->album_name, ctx->pl->name);
    log_command("Added album to playlist");
}

void print_playlist(playlist *pl)
{
    if (!pl)
    {
        printf("(No playlist)\n");
        return;
    }
    if (!pl->head)
    {
        printf("(Playlist \"%s\" is empty)\n", pl->name);
        return;
    }
    printf("Playlist: %s\n", pl->name);
    playlist_item *t = pl->head;
    int idx = 1;
    do
    {
        printf("%2d) ", idx);
        if (t->type == ITEM_SONG)
        {
            printf("[SONG] %s", t->song ? t->song->song_name : "(unknown)");
        }
        else
        {
            int tot = 0;
            songs_in_album *tmp = t->album ? t->album->song_head : NULL;
            while (tmp)
            {
                tot++;
                tmp = tmp->next_song;
            }
            if (t == pl->current && t->album_cur_song)
            {
                int k = 1;
                songs_in_album *x = t->album->song_head;
                while (x && x != t->album_cur_song)
                {
                    x = x->next_song;
                    k++;
                }
                printf("[ALBUM] %s - track %d/%d: %s", t->album->album_name, k, tot,
                       t->album_cur_song ? t->album_cur_song->song_name : "(unknown)");
            }
            else
            {
                printf("[ALBUM] %s - %d tracks", t->album ? t->album->album_name : "(unknown", tot);
            }
        }
        if (t == pl->current)
            printf("   <-- playing");
        printf("\n");
        t = t->next;
        idx++;
    } while (t != pl->head);
}

void play_next(playlist *pl)
{
    if (!pl || !pl->current)
    {
        printf("No playlist or empty.\n");
        return;
    }
    playlist_item *cur = pl->current;
    if (cur->type == ITEM_SONG)
    {
        pl->current = cur->next;
        printf("Moved to next playlist item.\n");
        return;
    }
    if (!cur->album)
    {
        pl->current = cur->next;
        return;
    }
    if (!cur->album_cur_song)
    {
        cur->album_cur_song = cur->album->song_head;
        if (!cur->album_cur_song)
        {
            cur->album_cur_song = NULL;
            pl->current = cur->next;
            return;
        }
        printf("Now playing album %s - %s\n", cur->album->album_name, cur->album_cur_song->song_name);
        return;
    }
    if (cur->album_cur_song->next_song)
    {
        cur->album_cur_song = cur->album_cur_song->next_song;
        printf("Now playing album %s - %s\n", cur->album->album_name, cur->album_cur_song->song_name);
        return;
    }
    cur->album_cur_song = NULL;
    pl->current = cur->next;
    printf("Finished album, moved to next playlist item.\n");
}

void play_prev(playlist *pl)
{
    if (!pl || !pl->current)
    {
        printf("No playlist or empty.\n");
        return;
    }
    playlist_item *cur = pl->current;
    if (cur->type == ITEM_SONG)
    {
        pl->current = cur->prev;
        printf("Moved to previous playlist item.\n");
        return;
    }
    if (!cur->album)
    {
        pl->current = cur->prev;
        return;
    }
    if (!cur->album_cur_song)
    {
        playlist_item *p = cur->prev;
        if (p && p->type == ITEM_ALBUM && p->album)
        {
            songs_in_album *s = p->album->song_head;
            if (s)
            {
                while (s->next_song)
                    s = s->next_song;
                p->album_cur_song = s;
            }
        }
        pl->current = p;
        printf("Moved to previous playlist item.\n");
        return;
    }
    if (cur->album->song_head == cur->album_cur_song)
    {
        cur->album_cur_song = NULL;
        printf("Moved album to not-started state.\n");
        return;
    }
    songs_in_album *s = cur->album->song_head;
    songs_in_album *prev = NULL;
    while (s && s != cur->album_cur_song)
    {
        prev = s;
        s = s->next_song;
    }
    if (prev)
    {
        cur->album_cur_song = prev;
        printf("Now playing album %s - %s\n", cur->album->album_name, cur->album_cur_song->song_name);
    }
}

void remove_playlist_item_by_index(component *ctx)
{
    if (!ctx || !ctx->pl || !ctx->pl->head)
    {
        printf("No playlist or empty.\n");
        return;
    }
    print_playlist(ctx->pl);
    char buf[64];
    if (!read_line("Enter playlist item number to remove: ", buf, sizeof(buf)))
        return;
    int idx = 0;
    if (sscanf(buf, "%d", &idx) != 1)
    {
        printf("Invalid number.\n");
        return;
    }
    playlist_item *t = ctx->pl->head;
    int i = 1;
    while (i < idx)
    {
        t = t->next;
        if (t == ctx->pl->head)
        {
            printf("Index out of range.\n");
            return;
        }
        i++;
    }
    /* single item */
    if (t->next == t && t->prev == t)
    {
        if (t->type == ITEM_SONG && t->song)
        {
            free(t->song->song_name);
            free(t->song);
        }
        free(t);
        ctx->pl->head = ctx->pl->current = NULL;
        printf("Removed last item; playlist empty.\n");
        return;
    }
    t->prev->next = t->next;
    t->next->prev = t->prev;
    if (ctx->pl->head == t)
        ctx->pl->head = t->next;
    if (ctx->pl->current == t)
        ctx->pl->current = t->next;
    if (t->type == ITEM_SONG && t->song)
    {
        free(t->song->song_name);
        free(t->song);
    }
    free(t);
    printf("Removed playlist item.\n");
}

void free_playlist(playlist *pl)
{
    if (!pl)
        return;
    if (pl->head)
    {
        playlist_item *t = pl->head->next;
        while (t != pl->head)
        {
            playlist_item *n = t->next;
            if (t->type == ITEM_SONG && t->song)
            {
                free(t->song->song_name);
                free(t->song);
            }
            free(t);
            t = n;
        }
        if (pl->head->type == ITEM_SONG && pl->head->song)
        {
            free(pl->head->song->song_name);
            free(pl->head->song);
        }
        free(pl->head);
    }
    if (pl->name)
        free(pl->name);
    free(pl);
}

int save_playlist_to_file(playlist *pl, const char *filename)
{
    if (!pl)
        return 1;
    FILE *f = fopen(filename, "w");
    if (!f)
        return 2;
    fprintf(f, "PLAYLIST \"%s\"\n", pl->name);
    if (pl->head)
    {
        playlist_item *t = pl->head;
        do
        {
            if (t->type == ITEM_ALBUM && t->album)
                fprintf(f, "A \"%s\"\n", t->album->album_name);
            else if (t->type == ITEM_SONG && t->song)
                fprintf(f, "S \"%s\"\n", t->song->song_name);
            t = t->next;
        } while (t != pl->head);
    }
    fclose(f);
    return 0;
}

static int parse_playlist_line(const char *line, char *type_out, char *name_out, size_t namesz)
{
    const char *p = line;
    while (*p && isspace((unsigned char)*p))
        p++;
    if (!*p)
        return 0;
    if (*p == 'A' || *p == 'S')
    {
        *type_out = *p;
        p++;
        while (*p && isspace((unsigned char)*p))
            p++;
        if (*p == '"')
        {
            p++;
            size_t i = 0;
            while (*p && *p != '"' && i + 1 < namesz)
            {
                name_out[i++] = *p++;
            }
            name_out[i] = '\0';
            return 1;
        }
        else
        {
            size_t i = 0;
            while (*p && *p != '\n' && i + 1 < namesz)
            {
                name_out[i++] = *p++;
            }
            name_out[i] = '\0';
            return 1;
        }
    }
    return 0;
}

songs_in_album *find_song_in_albums(album_info *albums, const char *songstr)
{
    album_info *a = albums;
    while (a)
    {
        songs_in_album *s = a->song_head;
        while (s)
        {
            if (strcmp(s->song_name, songstr) == 0)
                return s;
            s = s->next_song;
        }
        a = a->next_album;
    }
    return NULL;
}

playlist *load_playlist_from_file(const char *filename, album_info *albums, songs_in_album *library)
{
    FILE *f = fopen(filename, "r");
    if (!f)
        return NULL;
    char line[1024];
    char pname[256] = "playlist";
    if (fgets(line, sizeof(line), f))
    {
        if (sscanf(line, "PLAYLIST \"%255[^\"]\"", pname) != 1)
        {
            rewind(f);
            strcpy(pname, "playlist");
        }
    }
    playlist *pl = create_playlist(pname);
    while (fgets(line, sizeof(line), f))
    {
        char typ = 0;
        char name[512] = {0};
        if (!parse_playlist_line(line, &typ, name, sizeof(name)))
            continue;
        if (typ == 'A')
        {
            album_info *a = albums;
            while (a)
            {
                if (strcmp(a->album_name, name) == 0)
                    break;
                a = a->next_album;
            }
            if (a)
            {
                playlist_item *it = create_pl_item_album(a);
                playlist_append_item(pl, it);
            }
            /* unknown albums in file are skipped */
        }
        else if (typ == 'S')
        {
            songs_in_album *found = NULL;
            songs_in_album *lib = library;
            while (lib)
            {
                if (strcmp(lib->song_name, name) == 0)
                {
                    found = lib;
                    break;
                }
                lib = lib->next_song;
            }
            if (!found)
                found = find_song_in_albums(albums, name);
            songs_in_album *copy = (songs_in_album *)malloc(sizeof(songs_in_album));
            if (!copy)
            {
                perror("malloc");
                fclose(f);
                exit(1);
            }
            if (found)
                copy->song_name = str_duplicate(found->song_name);
            else
                copy->song_name = str_duplicate(name);
            copy->next_song = NULL;
            playlist_item *it = create_pl_item_song(copy);
            playlist_append_item(pl, it);
        }
    }
    fclose(f);
    return pl;
}
