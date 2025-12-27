#include "tree.h"
#include <cstdlib>
#include <ctime>

Playlist playlists[10];
int playlistCount = 0;

Lagu queue[50];
int qFront = 0, qRear = 0;

Lagu history[50];
int histTop = -1;

Lagu liked[50];
int likedCount = 0;

bool isPlaying = false;
Lagu currentSong;

string lower(string s) {
    for (int i = 0; i < s.length(); i++)
        s[i] = tolower(s[i]);
    return s;
}
void askLikeSong(Lagu l) {
    char c;
    cout << "Menyukai lagu ini? (y/n): ";
    cin >> c;
    cin.ignore();

    if (c == 'y' || c == 'Y') {
        if (isLiked(l)) {
            cout << "Lagu ini sudah ada di Liked Songs.\n";
        } else {
            liked[likedCount++] = l;
            cout << "Lagu ditambahkan ke Liked Songs.\n";
        }
    }
}


void createTree(adrNode &root) {
    root = NULL;
}

adrNode createNode(string genre) {
    adrNode p = new Node;
    p->genre = lower(genre);
    p->jumlahLagu = 0;
    p->left = p->right = NULL;
    return p;
}

void insertNode(adrNode &root, adrNode p) {
    if (!root)
        root = p;
    else if (p->genre < root->genre)
        insertNode(root->left, p);
    else if (p->genre > root->genre)
        insertNode(root->right, p);
}

adrNode searchNode(adrNode root, string genre) {
    if (!root) return NULL;
    if (lower(genre) == root->genre) return root;
    if (lower(genre) < root->genre)
        return searchNode(root->left, genre);
    return searchNode(root->right, genre);
}


bool playRandomByGenre(adrNode root, string genre) {
    adrNode g = searchNode(root, genre);
    if (!g || g->jumlahLagu == 0) {
        cout << "Genre tidak ditemukan / kosong.\n";
        return false;
    }

    int last = -1;
    while (true) {
        int idx;
        do { idx = rand() % g->jumlahLagu; } while (idx == last && g->jumlahLagu > 1);
        last = idx;

        Lagu l = g->listLagu[idx];
        cout << "Rekomendasi: " << l.judul << " - " << l.artis << endl;
        cout << "Putar lagu ini? (y/n): ";

        char c;
        cin >> c;
        cin.ignore();

        if (c == 'y' || c == 'Y') {
            if (isPlaying) {
                if (currentSong.judul != l.judul || currentSong.artis != l.artis) {
                    queue[qRear++] = l;
                    cout << "Lagu \"" << l.judul << "\" ditambahkan ke antrian.\n";
                }
            } else {
                currentSong = l;
                isPlaying = true;
                history[++histTop] = l;
                cout << "Memutar: " << l.judul << " - " << l.artis << endl;
                askLikeSong(l);
            }
            return true;
        }
    }
}



void collectByArtist(adrNode node, string key, Lagu arr[], int &n) {
    if (!node) return;

    for (int i = 0; i < node->jumlahLagu; i++)
        if (lower(node->listLagu[i].artis).find(key) != string::npos)
            arr[n++] = node->listLagu[i];

    collectByArtist(node->left, key, arr, n);
    collectByArtist(node->right, key, arr, n);
}

void playRandomByArtist(adrNode root, string artis) {
    Lagu kandidat[100];
    int total = 0;

    collectByArtist(root, lower(artis), kandidat, total);

    if (total == 0) {
        cout << "Artis tidak ditemukan.\n";
        return;
    }

    int last = -1;
    while (true) {
        int idx;
        do { idx = rand() % total; } while (idx == last && total > 1);
        last = idx;

        Lagu l = kandidat[idx];
        cout << "Rekomendasi: " << l.judul << " - " << l.artis << endl;
        cout << "Tambahkan ke antrian? (y/n): ";

        char c;
        cin >> c;
        cin.ignore();

        if (c == 'y' || c == 'Y') {
            if (isPlaying) {
                if (currentSong.judul != l.judul || currentSong.artis != l.artis) {
                    queue[qRear++] = l;
                    cout << "Lagu \"" << l.judul << "\" ditambahkan ke antrian.\n";
                }
            } else {
                currentSong = l;
                isPlaying = true;
                history[++histTop] = l;
                cout << "Memutar: " << l.judul << " - " << l.artis << endl;
                askLikeSong(l);
            }
            return;
        }
    }
}


void collectSong(adrNode node, string key, Lagu arr[], int &n) {
    if (!node) return;

    collectSong(node->left, key, arr, n);

    for (int i = 0; i < node->jumlahLagu; i++)
        if (lower(node->listLagu[i].judul).find(key) != string::npos ||
            lower(node->listLagu[i].artis).find(key) != string::npos)
            arr[n++] = node->listLagu[i];

    collectSong(node->right, key, arr, n);
}

void searchSong(adrNode root, string key) {
    Lagu hasil[100];
    int total = 0;

    collectSong(root, lower(key), hasil, total);

    if (total == 0) {
        cout << "Lagu / artis tidak ditemukan.\n";
        return;
    }

    for (int i = 0; i < total; i++)
        cout << i + 1 << ". " << hasil[i].judul << " - " << hasil[i].artis << endl;

    cout << "Pilih lagu (0 batal): ";
    int p; cin >> p; cin.ignore();
    if (p == 0) return;

    Lagu l = hasil[p - 1];

    cout << "1. Play\n2. Playlist\n3. Play + Playlist\nPilih: ";
    int op; cin >> op; cin.ignore();

    if (op == 1 || op == 3) {
        if (isPlaying) {
            if (currentSong.judul != l.judul || currentSong.artis != l.artis)
                queue[qRear++] = l;
        } else {
            currentSong = l;
            isPlaying = true;
            history[++histTop] = l;
            cout << "Memutar: " << l.judul << " - " << l.artis << endl;
            askLikeSong(l);
        }
    }

    if (op == 2 || op == 3) {
        if (!hasPlaylist())
            cout << "Playlist belum dibuat.\n";
        else {
            cout << "Masukkan ke playlist yang mana?\n";
            int idx = choosePlaylist();
            playlists[idx].lagu[playlists[idx].jumlah++] = l;
            cout << "Lagu berhasil ditambahkan ke playlist \"" << playlists[idx].nama << "\"\n";
        }
    }
}



void playNextFromQueue() {
    if (qFront == qRear) {
        cout << "Queue kosong\n";
        return;
    }

    currentSong = queue[qFront++];
    history[++histTop] = currentSong;
    isPlaying = true;

    cout << "Memutar: " << currentSong.judul << " - " << currentSong.artis << endl;
    askLikeSong(currentSong);
}

void skipSong() {
    if (qFront < qRear)
        playNextFromQueue();
    else
        cout << "Tidak ada lagu selanjutnya\n";
}

void showQueue() {
    cout << "Queue:\n";
    for (int i = qFront; i < qRear; i++)
        cout << "- " << queue[i].judul << " - " << queue[i].artis << endl;
}



void showLikedSongs() {
    if (likedCount == 0) {
        cout << "Belum ada lagu yang disukai.\n";
        return;
    }
    for (int i = 0; i < likedCount; i++)
        cout << "- " << liked[i].judul << " - " << liked[i].artis << endl;
}

void showHistory() {
    for (int i = histTop; i >= 0; i--)
        cout << "- " << history[i].judul << " - " << history[i].artis << endl;
}

void addPlaylist(string nama) {
    playlists[playlistCount].nama = nama;
    playlists[playlistCount].jumlah = 0;
    playlistCount++;
    cout << "Playlist \"" << nama << "\" berhasil dibuat.\n";
}

bool hasPlaylist() {
    return playlistCount > 0;
}

int choosePlaylist() {
    if (!hasPlaylist()) return -1;

    for (int i = 0; i < playlistCount; i++)
        cout << i + 1 << ". " << playlists[i].nama << endl;

    cout << "Pilih playlist: ";
    int p;
    cin >> p;
    cin.ignore();

    if (p < 1 || p > playlistCount) return -1;
    return p - 1;
}

void showPlaylistByIndex(int idx) {
    if (idx < 0 || idx >= playlistCount) {
        cout << "Playlist tidak valid.\n";
        return;
    }

    if (playlists[idx].jumlah == 0) {
        cout << "Playlist kosong.\n";
        return;
    }

    cout << "Playlist \"" << playlists[idx].nama << "\":\n";
    for (int i = 0; i < playlists[idx].jumlah; i++) {
        cout << "- " << playlists[idx].lagu[i].judul
             << " - " << playlists[idx].lagu[i].artis << endl;
    }
}

void playFromPlaylist(int idx) {
    if (idx < 0 || idx >= playlistCount || playlists[idx].jumlah == 0) {
        cout << "Playlist kosong / tidak valid.\n";
        return;
    }

    Lagu l = playlists[idx].lagu[0];

    if (isPlaying) {
        queue[qRear++] = l;
        cout << "Lagu \"" << l.judul << "\" ditambahkan ke antrian.\n";
    } else {
        currentSong = l;
        isPlaying = true;
        history[++histTop] = l;
        cout << "Memutar: " << l.judul << " - " << l.artis << endl;
        askLikeSong(l);
    }
}
bool isLiked(Lagu l) {
    for (int i = 0; i < likedCount; i++) {
        if (liked[i].judul == l.judul &&
            liked[i].artis == l.artis) {
            return true;
        }
    }
    return false;
}
