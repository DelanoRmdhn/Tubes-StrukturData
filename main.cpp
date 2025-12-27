#include "tree.h"
#include <ctime>

int main() {
    srand(time(NULL));

    adrNode root;
    createTree(root);

    string genres[] = {
        "pop","rock","indie","edm","hiphop",
        "hipdut","k-pop","lofi","jazz","classical"
    };

    for (int i = 0; i < 10; i++)
        insertNode(root, createNode(genres[i]));

    adrNode pop    = searchNode(root, "pop");
    adrNode indie  = searchNode(root, "indie");
    adrNode hipdut = searchNode(root, "hipdut");
    adrNode hiphop = searchNode(root, "hiphop");

    indie->listLagu[indie->jumlahLagu++] = {"Disarankan Di Bandung","Dongker, Jason Ranti"};
    indie->listLagu[indie->jumlahLagu++] = {"Malibu Nights","LANY"};
    indie->listLagu[indie->jumlahLagu++] = {"ILYSB","LANY"};
    indie->listLagu[indie->jumlahLagu++] = {"Super Far","LANY"};
    indie->listLagu[indie->jumlahLagu++] = {"Robbers","The 1975"};
    indie->listLagu[indie->jumlahLagu++] = {"Somebody Else","The 1975"};
    indie->listLagu[indie->jumlahLagu++] = {"About You","The 1975"};
    indie->listLagu[indie->jumlahLagu++] = {"I Always Wanna Die Sometimes","The 1975"};
    indie->listLagu[indie->jumlahLagu++] = {"Autumn","NIKI"};
    indie->listLagu[indie->jumlahLagu++] = {"Take A Chance With Me","NIKI"};
    indie->listLagu[indie->jumlahLagu++] = {"High School In Jakarta","NIKI"};

    pop->listLagu[pop->jumlahLagu++] = {"XXL","LANY"};
    pop->listLagu[pop->jumlahLagu++] = {"you!","LANY"};
    pop->listLagu[pop->jumlahLagu++] = {"Mean It","LANY"};
    pop->listLagu[pop->jumlahLagu++] = {"anything 4 u","LANY"};
    pop->listLagu[pop->jumlahLagu++] = {"Love Story","Taylor Swift"};
    pop->listLagu[pop->jumlahLagu++] = {"Blank Space","Taylor Swift"};

    hipdut->listLagu[hipdut->jumlahLagu++] = {"Bintang 5","Tenxi, Jemsi"};
    hipdut->listLagu[hipdut->jumlahLagu++] = {"Berubah","Tenxi"};
    hipdut->listLagu[hipdut->jumlahLagu++] = {"SO ASU","Naykilla"};
    hipdut->listLagu[hipdut->jumlahLagu++] = {"Kasih Aba Aba","Naykilla, Tenxi, Jemsi"};
    hipdut->listLagu[hipdut->jumlahLagu++] = {"Garam Dan Mengkudu","Naykilla, Tenxi, Jemsi"};
    hipdut->listLagu[hipdut->jumlahLagu++] = {"Kasih Tau Mama (Malam Minggu)","Rombongan Koplo"};

    hiphop->listLagu[hiphop->jumlahLagu++] = {"Ngapain Repot","Toton Caribo, Wizz Baker, Fresly Nikijuluw"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"Tabola Bale","Silet Open Up, Jacson Seran, Juan Reza, Diva Aurel"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"MODE PESAWAT","Dandy Barakati, Dante Nababan"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"Orang Baru Lebe Gacor","Ecko Show, Juan Reza, Chesylino"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"Stecu Stecu","Faris Adam"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"Ubur Ubur Ikan Lele","Juan Reza, Jacson Zeran, Chesylino"};
    hiphop->listLagu[hiphop->jumlahLagu++] = {"PICA PICA","Juan Reza"};

    string fav[3];
    cout << "Pilih 3 genre favorit\n";
    for (int i = 0; i < 3; i++) {
        cout << "Genre " << i + 1 << ": ";
        getline(cin, fav[i]);
    }

    int pil;
    do {
        cout << "\n1. Play dari Genre Favorit\n";
        cout << "2. Play by Genre\n";
        cout << "3. Play by Artist\n";
        cout << "4. Search Lagu atau artist \n";
        cout << "5. Buat Playlist\n";
        cout << "6. Lihat Playlist\n";
        cout << "7. Play Next\n";
        cout << "8. Skip Song\n";
        cout << "9. Lihat Queue\n";
        cout << "10. Liked Songs\n";
        cout << "11. History\n";
        cout << "12. Keluar\n";
        cout << "Pilih: ";
        cin >> pil;
        cin.ignore();
if (pil == 1) {
    cout << "Pilih genre favorit:\n";
    for (int i = 0; i < 3; i++) {
        cout << i + 1 << ". " << fav[i] << endl;
    }

    int g;
    cout << "Pilih genre: ";
    cin >> g;
    cin.ignore();

    if (g >= 1 && g <= 3) {
        playRandomByGenre(root, fav[g - 1]);
    }
}


       else if (pil == 2) {
        string g;
        cout << "Genre: ";
        getline(cin, g);
        playRandomByGenre(root, g);
}

        else if (pil == 3) {
            string a;
            cout << "Artis: ";
            getline(cin, a);
            playRandomByArtist(root, a);
        }
        else if (pil == 4) {
            string k;
            cout << "Cari: ";
            getline(cin, k);
            searchSong(root, k);
        }
        else if (pil == 5) {
            string n;
            cout << "Nama playlist: ";
            getline(cin, n);
            addPlaylist(n);
        }
        else if (pil == 6) {
            if (!hasPlaylist())
                cout << "Playlist belum ada\n";
            else {
                int idx = choosePlaylist();
                if (idx != -1) {
                    showPlaylistByIndex(idx);
                    char c;
                    cout << "Putar playlist ini? (y/n): ";
                    cin >> c;
                    cin.ignore();
                    if (c == 'y' || c == 'Y')
                        playFromPlaylist(idx);
                }
            }
        }
        else if (pil == 7) playNextFromQueue();
        else if (pil == 8) skipSong();
        else if (pil == 9) showQueue();
        else if (pil == 10) showLikedSongs();
        else if (pil == 11) showHistory();

    } while (pil != 12);

    cout << "Makasih udah pake aplikasi ini\n";
    return 0;
}
