#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_structures.h"
#include "utils.h"
#include "songs.h"
#include "albums.h"
#include "playlist.h"

int main(void) {
    component ctx;
    ctx.library = NULL;
    ctx.albums = NULL;
    ctx.pl = NULL;

    ctx.library = load_songs_library("songs.txt");
    load_albums_from_file(&ctx.albums, "albums.txt");
    ctx.pl = load_playlist_from_file("playlist.txt", ctx.albums, ctx.library);
    if (ctx.pl) printf("Loaded playlist: %s\n", ctx.pl->name);

    for (;;) {
        printf("\n=== WELCOME TO C - UNPLUGGED ===\n");
        printf("1  List all songs in library\n");
        printf("2  List all albums\n");
        printf("3  Create a new album (auto-saves)\n");
        printf("4  Add song from library to an album (auto-saves)\n");
        printf("5  View songs of an album\n");
        printf("6  Delete a song from an album (auto-saves)\n");
        printf("7  Delete an album (auto-saves)\n");
        printf("8  Create playlist\n");
        printf("9  Add a single song (from library) to playlist\n");
        printf("10 Add an album to playlist\n");
        printf("11 Play next (expand-on-play for albums)\n");
        printf("12 Play previous\n");
        printf("13 Remove item from playlist\n");
        printf("14 View playlist\n");
        printf("15 Save albums now\n");
        printf("0  Exit\n");

        char choicebuf[64];
        if (!read_line("Enter choice: ", choicebuf, sizeof(choicebuf))) break;
        int choice = -1;
        if (sscanf(choicebuf, "%d", &choice) != 1) { printf("Invalid choice.\n"); continue; }

        char logbuf[128];
        snprintf(logbuf, sizeof(logbuf), "User choice %d", choice);
        log_command(logbuf);

        switch (choice) {
            case 0: {
                if (save_albums_to_file(ctx.albums, "albums.txt") == 0) printf("Albums saved.\n"); else printf("Failed to save albums.\n");
                if (ctx.pl) {
                    if (save_playlist_to_file(ctx.pl, "playlist.txt") == 0) printf("Playlist saved.\n"); else printf("Failed to save playlist.\n");
                }
                free_playlist(ctx.pl);
                free_all_albums(ctx.albums);
                free_songs_library(ctx.library);
                printf("Goodbye!\n");
                return 0;
            }
            case 1:
                list_songs_library(ctx.library);
                break;
            case 2:
                list_albums(ctx.albums);
                break;
            case 3:
                add_new_album(&ctx);
                break;
            case 4:
                add_song_to_album_from_library(&ctx);
                break;
            case 5:
                view_songs_of_album(&ctx);
                break;
            case 6:
                delete_song_from_album_by_serial(&ctx);
                break;
            case 7:
                delete_album_by_serial(&ctx);
                break;
            case 8: {
                if (ctx.pl) {
                    char buf[8];
                    if (!read_line("Replace current playlist? (y/n): ", buf, sizeof(buf))) break;
                    if (buf[0] == 'y' || buf[0] == 'Y') { free_playlist(ctx.pl); char name[128]; if (!read_line("Enter playlist name: ", name, sizeof(name))) break; ctx.pl = create_playlist(name); }
                } else { char name[128]; if (!read_line("Enter playlist name: ", name, sizeof(name))) break; ctx.pl = create_playlist(name); }
                break;
            }
            case 9:
                add_library_song_to_playlist(&ctx);
                break;
            case 10:
                add_album_to_playlist(&ctx);
                break;
            case 11:
                if (ctx.pl) play_next(ctx.pl);
                else printf("No playlist.\n");
                break;
            case 12:
                if (ctx.pl) play_prev(ctx.pl);
                else printf("No playlist.\n");
                break;
            case 13:
                remove_playlist_item_by_index(&ctx);
                break;
            case 14:
                print_playlist(ctx.pl);
                break;
            case 15:
                if (save_albums_to_file(ctx.albums, "albums.txt") == 0) printf("Albums saved.\n"); else printf("Save failed.\n");
                break;
            default:
                printf("Unknown choice.\n");
                break;
        }
    }

    return 0;
}
