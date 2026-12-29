// Census of block pairs with equal prime support (Erdos 931 finite partial).
// gen: sliding-window support hash (sum of splitmix64(p) over support primes),
//      records (hash64, packed n|L) partitioned into 256 bucket files by hash top byte.
//      Checkpoint after each length: progress file with bucket sizes; resume truncates.
// sort: read buckets from one or more gen dirs, sort, emit candidate pairs
//       (equal hash, disjoint, k1>=k2) for exact verification elsewhere.
#include <bits/stdc++.h>
#include <sys/stat.h>
#include <unistd.h>
using namespace std;
static inline uint64_t splitmix64(uint64_t x){
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
struct Rec{ uint64_t hash; uint64_t packed; };
static_assert(sizeof(Rec)==16,"");

int gen(int N,int Lmin,int Lmax,const string& dir){
    mkdir(dir.c_str(),0755);
    int M=N+Lmax+5;
    vector<int> spf(M+1,0);
    for(int i=2;i<=M;i++){ if(!spf[i]){spf[i]=i; if((long long)i*i<=M) for(long long j=1LL*i;j<=M;j+=i) if(!spf[j]) spf[j]=i;} }
    spf[1]=1;
    string progPath=dir+"/progress.txt";
    int startL=Lmin; long long total=0;
    vector<long long> sizes(256,0);
    FILE* pf=fopen(progPath.c_str(),"r");
    bool resume=false;
    if(pf){ int lastL; if(fscanf(pf,"%d %lld",&lastL,&total)==2){
        for(int b=0;b<256;b++) fscanf(pf,"%lld",&sizes[b]);
        startL=lastL+1; resume=true;
        printf("resume: lastL=%d total=%lld\n",lastL,total);} fclose(pf); }
    vector<FILE*> out(256);
    for(int b=0;b<256;b++){
        string p=dir+"/bucket_"+to_string(b)+".bin";
        if(resume) truncate(p.c_str(),sizes[b]);
        out[b]=fopen(p.c_str(),"ab");
        if(!out[b]){perror(p.c_str());return 1;}
    }
    vector<vector<Rec>> buf(256);
    for(int b=0;b<256;b++) buf[b].reserve(8192);
    auto flushb=[&](int b){ if(!buf[b].empty()){ fwrite(buf[b].data(),16,buf[b].size(),out[b]); buf[b].clear(); } };
    vector<int> cnt(M+1,0);
    vector<int> touched; touched.reserve(4096);
    auto t0=chrono::steady_clock::now();
    for(int L=startL;L<=Lmax;L++){
        uint64_t hash=0;
        // init window n=0: elements 1..L
        for(int m=2;m<=L;m++){ int x=m; while(x>1){int p=spf[x]; while(x%p==0)x/=p;
            if(cnt[p]==0){hash+=splitmix64(p); touched.push_back(p);} cnt[p]++; } }
        for(int n=0;n<=N;n++){
            int b=(int)(hash>>56);
            buf[b].push_back({hash,(uint64_t)(uint32_t)n|((uint64_t)(uint32_t)L<<32)});
            if(buf[b].size()>=8192) flushb(b);
            total++;
            if(n==N) break;
            int rem=n+1, add=n+L+1;
            if(rem>=2){ int x=rem; while(x>1){int p=spf[x]; while(x%p==0)x/=p;
                cnt[p]--; if(cnt[p]==0) hash-=splitmix64(p);} }
            { int x=add; while(x>1){int p=spf[x]; while(x%p==0)x/=p;
                if(cnt[p]==0){hash+=splitmix64(p); touched.push_back(p);} cnt[p]++; } }
        }
        for(int b=0;b<256;b++){ flushb(b); fflush(out[b]); }
        for(int p:touched) cnt[p]=0; touched.clear();
        // checkpoint
        FILE* pf2=fopen(progPath.c_str(),"w");
        fprintf(pf2,"%d %lld",L,total);
        for(int b=0;b<256;b++){ struct stat st; string p=dir+"/bucket_"+to_string(b)+".bin";
            stat(p.c_str(),&st); fprintf(pf2," %lld",(long long)st.st_size); }
        fprintf(pf2,"\n"); fclose(pf2);
        double el=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
        printf("L=%d done total=%lld elapsed=%.1fs\n",L,total,el); fflush(stdout);
    }
    for(int b=0;b<256;b++) fclose(out[b]);
    printf("GEN DONE total=%lld\n",total);
    return 0;
}
int sortmode(vector<string> dirs,const string& outpath){
    FILE* out=fopen(outpath.c_str(),"w");
    long long cand=0, recs=0;
    vector<Rec> v;
    for(int b=0;b<256;b++){
        v.clear();
        for(auto&d:dirs){ string p=d+"/bucket_"+to_string(b)+".bin";
            FILE* f=fopen(p.c_str(),"rb"); if(!f){perror(p.c_str());return 1;}
            fseek(f,0,SEEK_END); long sz=ftell(f); fseek(f,0,SEEK_SET);
            size_t old=v.size(); v.resize(old+sz/16);
            if(sz) fread(v.data()+old,16,sz/16,f);
            fclose(f); }
        recs+=v.size();
        sort(v.begin(),v.end(),[](const Rec&a,const Rec&c){
            return a.hash!=c.hash?a.hash<c.hash:a.packed<c.packed;});
        for(size_t i=0;i<v.size();){
            size_t j=i; while(j<v.size()&&v[j].hash==v[i].hash) j++;
            for(size_t a=i;a<j;a++) for(size_t c=a+1;c<j;c++){
                long long n1=v[a].packed&0xffffffffLL, k1=v[a].packed>>32;
                long long n2=v[c].packed&0xffffffffLL, k2=v[c].packed>>32;
                // order: first block earlier, k_first>=k_second, n_second>=n_first+k_first
                if(n1+k1<=n2 && k1>=k2){ fprintf(out,"%lld %lld %lld %lld\n",n1,k1,n2,k2); cand++; }
                else if(n2+k2<=n1 && k2>=k1){ fprintf(out,"%lld %lld %lld %lld\n",n2,k2,n1,k1); cand++; }
            }
            i=j;
        }
        if(b%32==0){printf("bucket %d recs=%lld cand=%lld\n",b,recs,cand);fflush(stdout);}
    }
    fclose(out);
    printf("SORT DONE recs=%lld candidates=%lld\n",recs,cand);
    return 0;
}
int main(int argc,char**argv){
    if(argc<2) return 1;
    string mode=argv[1];
    if(mode=="gen") return gen(atoi(argv[2]),atoi(argv[3]),atoi(argv[4]),argv[5]);
    if(mode=="sort"){ vector<string> dirs; for(int i=3;i<argc;i++)dirs.push_back(argv[i]);
        return sortmode(dirs,argv[2]); }
    return 1;
}
