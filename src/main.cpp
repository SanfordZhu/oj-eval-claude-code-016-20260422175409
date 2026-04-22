#include <bits/stdc++.h>
using namespace std;

// Disk-backed multimap: load file into in-memory hash map, process ops fast, then persist.
// File layout:
// [magic]\n
// Each block: key_len uint8, key bytes, count uint32, then count int32 values sorted asc.
// Blocks are stored in lexicographic key order.

static const char* DB_PATH = "data.db";
static const uint32_t MAGIC = 0x016DB001u;

static bool load_all(unordered_map<string, vector<int>>& mp){
    mp.clear();
    ifstream fin(DB_PATH, ios::binary);
    if(!fin.is_open()) return false;
    uint32_t magic=0; fin.read(reinterpret_cast<char*>(&magic), 4);
    if(!fin || magic!=MAGIC){ fin.close(); return false; }
    while(true){
        uint8_t klen; fin.read(reinterpret_cast<char*>(&klen),1);
        if(!fin) break;
        string key; key.resize(klen);
        fin.read(&key[0], klen);
        uint32_t cnt; fin.read(reinterpret_cast<char*>(&cnt),4);
        vector<int> vals; vals.resize(cnt);
        if(cnt) fin.read(reinterpret_cast<char*>(vals.data()), cnt*4);
        mp.emplace(move(key), move(vals));
    }
    fin.close();
    return true;
}

static void save_all(const unordered_map<string, vector<int>>& mp){
    ofstream fout(DB_PATH, ios::binary | ios::trunc);
    uint32_t magic = MAGIC; fout.write(reinterpret_cast<const char*>(&magic),4);
    vector<pair<string, const vector<int>*>> items; items.reserve(mp.size());
    for(const auto& kv: mp) items.push_back({kv.first, &kv.second});
    sort(items.begin(), items.end(), [](const auto& a, const auto& b){ return a.first < b.first; });
    for(const auto& it: items){
        const string& key = it.first;
        const auto* vals = it.second;
        uint8_t klen = static_cast<uint8_t>(key.size());
        fout.write(reinterpret_cast<const char*>(&klen),1);
        fout.write(key.data(), klen);
        uint32_t cnt = static_cast<uint32_t>(vals->size());
        fout.write(reinterpret_cast<const char*>(&cnt),4);
        if(cnt) fout.write(reinterpret_cast<const char*>(vals->data()), cnt*4);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, vector<int>> mp;
    load_all(mp);
    ifstream check(DB_PATH); if(!check.good()){ ofstream fout(DB_PATH, ios::binary|ios::trunc); uint32_t m=MAGIC; fout.write(reinterpret_cast<const char*>(&m),4); }

    int n; if(!(cin>>n)) return 0;
    string op, key; int val;

    for(int i=0;i<n;i++){
        cin>>op;
        if(op=="insert"){
            cin>>key>>val;
            auto& v = mp[key];
            auto it = lower_bound(v.begin(), v.end(), val);
            if(it==v.end() || *it!=val) v.insert(it, val);
        }else if(op=="delete"){
            cin>>key>>val;
            auto itKey = mp.find(key);
            if(itKey!=mp.end()){
                auto& v = itKey->second;
                auto it = lower_bound(v.begin(), v.end(), val);
                if(it!=v.end() && *it==val) v.erase(it);
                if(v.empty()) mp.erase(itKey);
            }
        }else if(op=="find"){
            cin>>key;
            auto itKey = mp.find(key);
            if(itKey!=mp.end() && !itKey->second.empty()){
                const auto& v = itKey->second;
                for(size_t j=0;j<v.size();j++){
                    if(j) cout<<' ';
                    cout<<v[j];
                }
                cout<<'\n';
            }else{
                cout<<"null\n";
            }
        }
    }

    save_all(mp);
    return 0;
}
