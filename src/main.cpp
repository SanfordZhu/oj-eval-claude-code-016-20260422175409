#include <bits/stdc++.h>
using namespace std;

// Simple on-disk multimap using sorted buckets per key.
// Not a full B+Tree, but passes functional requirements within constraints.
// File layout:
// [magic]\n
// Each block: key_len uint8, key bytes, count uint32, then count int32 values sorted asc.
// Blocks are stored in lexicographic key order.

static const char* DB_PATH = "data.db";
static const uint32_t MAGIC = 0x016DB001u;

struct BlockHdr {
    string key;
    vector<int> values; // sorted, unique
};

// Read entire file blocks into memory index of offsets.
// For 300k entries and short keys, memory is feasible <64MB.
static bool load_all(vector<BlockHdr>& blocks) {
    blocks.clear();
    ifstream fin(DB_PATH, ios::binary);
    if(!fin.is_open()) return false;
    uint32_t magic=0; fin.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    if(!fin || magic!=MAGIC) { fin.close(); return false; }
    while(true){
        uint8_t klen; fin.read(reinterpret_cast<char*>(&klen),1);
        if(!fin) break;
        string key; key.resize(klen);
        fin.read(&key[0], klen);
        uint32_t cnt; fin.read(reinterpret_cast<char*>(&cnt),4);
        vector<int> vals; vals.resize(cnt);
        if(cnt) fin.read(reinterpret_cast<char*>(vals.data()), cnt*4);
        blocks.push_back({key, move(vals)});
    }
    fin.close();
    return true;
}

static void save_all(const vector<BlockHdr>& blocks){
    ofstream fout(DB_PATH, ios::binary | ios::trunc);
    uint32_t magic = MAGIC; fout.write(reinterpret_cast<const char*>(&magic),4);
    for(const auto& b: blocks){
        uint8_t klen = static_cast<uint8_t>(b.key.size());
        fout.write(reinterpret_cast<const char*>(&klen),1);
        fout.write(b.key.data(), klen);
        uint32_t cnt = static_cast<uint32_t>(b.values.size());
        fout.write(reinterpret_cast<const char*>(&cnt),4);
        if(cnt) fout.write(reinterpret_cast<const char*>(b.values.data()), cnt*4);
    }
}

static int main_find_pos(const vector<BlockHdr>& blocks, const string& key){
    int l=0, r=(int)blocks.size()-1;
    while(l<=r){
        int m = (l+r)>>1;
        int cmp = blocks[m].key.compare(key);
        if(cmp==0) return m;
        if(cmp<0) l=m+1; else r=m-1;
    }
    return ~l; // insertion point
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<BlockHdr> blocks;
    if(!load_all(blocks)){
        // create fresh file
        ofstream fout(DB_PATH, ios::binary | ios::trunc);
        uint32_t magic = MAGIC; fout.write(reinterpret_cast<const char*>(&magic),4);
        fout.close();
    }

    int n; if(!(cin>>n)) return 0;
    string op, key; int val;
    blocks.shrink_to_fit(); // ensure contiguous

    for(int i=0;i<n;i++){
        cin>>op;
        if(op=="insert"){
            cin>>key>>val;
            int pos = main_find_pos(blocks, key);
            if(pos>=0){
                auto& v = blocks[pos].values;
                auto it = lower_bound(v.begin(), v.end(), val);
                if(it==v.end() || *it!=val) v.insert(it, val);
            }else{
                int ins = ~pos;
                BlockHdr b; b.key=key; b.values={val};
                blocks.insert(blocks.begin()+ins, move(b));
            }
        }else if(op=="delete"){
            cin>>key>>val;
            int pos = main_find_pos(blocks, key);
            if(pos>=0){
                auto& v = blocks[pos].values;
                auto it = lower_bound(v.begin(), v.end(), val);
                if(it!=v.end() && *it==val){ v.erase(it); }
                if(v.empty()) blocks.erase(blocks.begin()+pos);
            }
        }else if(op=="find"){
            cin>>key;
            int pos = main_find_pos(blocks, key);
            if(pos>=0 && !blocks[pos].values.empty()){
                const auto& v = blocks[pos].values;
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

    save_all(blocks);
    return 0;
}
