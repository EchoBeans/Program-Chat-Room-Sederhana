#include <iostream>
#include <map>
#include <queue>
#include <vector>
#include <string>
#include <stack>
#include <set>

using namespace std;

// Struktur Pesan
struct Message {
    string from;
    string to;
    string text;
};

// GRAPH untuk relasi pengguna
class Graph {
private:
    map<string, vector<string>> adj;    

public:
    void addUser(const string& user) {
        if (adj.find(user) == adj.end()) {
            adj[user] = {};
            cout << "User '" << user << "' berhasil ditambahkan.\n";
        } else {
            cout << "User sudah ada.\n";
        }
    }

    void addFriendship(const string& a, const string& b) {
        if (adj.find(a) == adj.end() || adj.find(b) == adj.end()) {
            cout << "Salah satu user tidak ditemukan.\n";
            return;
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
        cout << "Pertemanan antara " << a << " dan " << b << " ditambahkan.\n";
    }

    // BFS untuk cek koneksi
    bool isConnected(const string& a, const string& b) {
        if (adj.find(a) == adj.end() || adj.find(b) == adj.end()) return false;

        queue<string> q;
        set<string> visited;

        q.push(a);
        visited.insert(a);

        while (!q.empty()) {
            string curr = q.front();
            q.pop();

            if (curr == b) return true;

            for (auto& neighbor : adj[curr]) {
                if (!visited.count(neighbor)) {
                    visited.insert(neighbor);
                    q.push(neighbor);
                }
            }
        }
        return false;
    }
};


// QUEUE untuk pesan masuk
class MessageQueue {
private:
    queue<Message> q;

public:
    void sendMessage(const string& from, const string& to, const string& text) {
        q.push({from, to, text});
        cout << "Pesan berhasil dikirim.\n";
    }

    void readMessage() {
        if (q.empty()) {
            cout << "Tidak ada pesan.\n";
            return;
        }

        Message m = q.front();
        q.pop();

        cout << "\n--- Pesan Masuk ---\n";
        cout << "Dari : " << m.from << "\n";
        cout << "Ke   : " << m.to << "\n";
        cout << "Isi  : " << m.text << "\n";
        cout << "-------------------\n";
    }
};

// MENU UTAMA
int main() {
    Graph graph;
    MessageQueue mq;

    int pilihan;
    string userA, userB, pesan;

    while (true) {
        cout << "\n==== APLIKASI CHAT SEDERHANA ====\n";
        cout << "1. Tambah User\n";
        cout << "2. Tambah Pertemanan\n";
        cout << "3. Kirim Pesan\n";
        cout << "4. Baca Pesan (Dequeue)\n";
        cout << "5. Cek apakah dua user terhubung\n";
        cout << "6. Keluar\n";
        cout << "Pilih: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
        case 1:
            cout << "Masukkan nama user: ";
            getline(cin, userA);
            graph.addUser(userA);
            break;

        case 2:
            cout << "User 1: ";
            getline(cin, userA);
            cout << "User 2: ";
            getline(cin, userB);
            graph.addFriendship(userA, userB);
            break;

        case 3:
            cout << "Dari: ";
            getline(cin, userA);
            cout << "Ke  : ";
            getline(cin, userB);
            cout << "Isi pesan: ";
            getline(cin, pesan);
            mq.sendMessage(userA, userB, pesan);
            break;

        case 4:
            mq.readMessage();
            break;

        case 5:
            cout << "User 1: ";
            getline(cin, userA);
            cout << "User 2: ";
            getline(cin, userB);
            if (graph.isConnected(userA, userB))
                cout << "Mereka TERHUBUNG.\n";
            else
                cout << "Tidak terhubung.\n";
            break;

        case 6:
            cout << "Program selesai.\n";
            return 0;

        default:
            cout << "Pilihan tidak valid.\n";
        }
    }

    return 0;
}
