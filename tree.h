#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Lagu {
    string judul;
    string artis;
};

struct Node {
    string genre;
    Lagu listLagu[50];
    int jumlahLagu;
    Node *left, *right;
};

typedef Node* adrNode;

struct Playlist {
    string nama;
    Lagu lagu[50];
    int jumlah;
};

void createTree(adrNode &root);
adrNode createNode(string genre);
void insertNode(adrNode &root, adrNode p);
adrNode searchNode(adrNode root, string genre);
bool playRandomByGenre(adrNode root, string genre);
void playRandomByArtist(adrNode root, string artis);
void searchSong(adrNode root, string key);
void addPlaylist(string nama);
bool hasPlaylist();
int choosePlaylist();
void showPlaylistByIndex(int idx);
void playFromPlaylist(int idx);
void playNextFromQueue();
void skipSong();
void showQueue();
void showLikedSongs();
void showHistory();
bool isLiked(Lagu l);
string lower(string s);

#endif

