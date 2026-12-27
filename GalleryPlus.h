// Outfit Gallery Plus, modified 2026-12-26, GPL-3.0. No changes to equipment records.
#pragma once
#include <fstream>
#include <atomic>
#include <map>
#include <set>
#include <mutex>
#include <string>
#include <cstdint>
#include <string_view>
#include <vector>
#include <algorithm>
namespace Gallery::Plus {
inline constexpr const char* labels[]={"原版浏览","全部服装","头部","面部","颈部","上身","下身","内衣","手部","腿部","足部","腰部","背部","饰品","其他","单件收藏"};
inline constexpr unsigned pageSize=240;
inline std::string lower(std::string s){for(auto& c:s)if(c>='A'&&c<='Z')c+=32;return s;}
inline std::string key(const std::string& p,unsigned id){return lower(p)+"|"+std::to_string(id);}
inline std::string path(const char* file){return std::string("Data/SKSE/Plugins/OutfitGallery/")+file;}
struct Config{
    std::map<std::string,std::string> titles;
    std::map<std::string,unsigned> overrides;
    Config(){
        std::ifstream f(path("PlusNames.tsv"));std::string s;
        while(std::getline(f,s)){
            auto i=s.find('\t');if(i==s.npos)continue;
            auto p=s.substr(0,i),m=s.substr(i+1);
            for(auto& c:m)if(c=='#')c=' ';
            titles[lower(p)]=m+"  /  "+p;
        }
        std::ifstream g(path("PlusSlots.tsv"));
        while(std::getline(g,s)){
            auto i=s.find('\t');if(i==s.npos)continue;
            for(unsigned j=2;j<=14;j++)if(s.substr(i+1)==labels[j])overrides[lower(s.substr(0,i))]|=1u<<j;
        }
    }
};
inline const Config& config(){static const Config c;return c;}
inline const std::string& title(const std::string& p){
    const auto& names=config().titles;auto it=names.find(lower(p));return it==names.end()?p:it->second;
}
inline bool match(const std::string& p,const std::string& q){return q.empty()||lower(title(p)).find(lower(q))!=std::string::npos;}
inline unsigned classify(std::string name,unsigned slots){
    name=lower(name);unsigned out=0;
    auto has=[&](std::initializer_list<const char*> words){for(auto w:words)if(name.find(w)!=name.npos)return true;return false;};
    auto add=[&](unsigned i,bool yes){if(yes)out|=1u<<i;};
    auto slot=[&](int n){return (slots&(1u<<(n-30)))!=0;};
    add(2,slot(30)||slot(31)||slot(42)||slot(41)||has({"帽","头盔","头饰","假发","wig","helmet","hood","circlet"}));
    add(3,slot(44)||has({"太阳镜","面罩","面具","眼镜","眼罩","口罩","mask","glasses","blindfold"}));
    add(4,slot(35)||slot(45)||has({"项链","领结","围巾","颈","项圈","necklace","scarf","collar","choker"}));
    add(5,slot(32)||slot(56)||has({"胸甲","上衣","上装","护肩","肩衣","肩甲","pauldron","连衣裙","外套","衬衫","dress","shirt","jacket","corset","cuirass"}));
    add(6,slot(49)||slot(52)||has({"下装","裤","裙","skirt","pants","trouser","shorts"}));
    add(7,name.ends_with(" bra")||name=="bra"||has({"内衣","内裤","胸罩","文胸","乳贴","胸衣","bra "," bra-","panty","panties","lingerie","underwear","thong","bikini","比基尼"}));
    add(8,slot(33)||slot(34)||has({"手套","臂甲","护臂","护腕","手甲","glove","gauntlet","bracer"}));
    add(9,slot(38)||slot(53)||slot(54)||has({"袜","腿","stocking","sock","tights","garter","greave","leggings","pantyhose"}));
    add(10,slot(37)||has({"美趾","脚趾","鞋","靴","boot","heels","shoe","sandal"}));
    add(11,has({"腰","belt","waist"}));
    add(12,slot(46)||slot(47)||has({"披风","披肩","披巾","尾巴"," tail","背包","斗篷","翅膀","cape","cloak","backpack","wings"}));
    add(13,slot(36)||slot(43)||slot(61)||has({"美甲","肚脐钉","戒指","耳环","耳饰","手镯","earring","bracelet"," ring"}));
    return out?out:(1u<<14);
}
inline std::atomic<unsigned> revision{0};
struct Favorites{
    std::mutex mutex;std::set<std::string> ids;
    Favorites(){std::ifstream f(path("PlusFavorites.txt"));std::string s;while(std::getline(f,s))if(!s.empty())ids.insert(s);}
    bool has(const std::string& k){std::scoped_lock lock(mutex);return ids.count(k)!=0;}
    bool toggle(const std::string& k){
        std::scoped_lock lock(mutex);auto next=ids;if(!next.erase(k))next.insert(k);
        std::ofstream f(path("PlusFavorites.txt"));for(auto& id:next)f<<id<<'\n';f.close();
        if(!f)return false;ids.swap(next);++revision;return true;
    }
};
inline Favorites& favorites(){static Favorites f;return f;}
struct Filter {
    unsigned group{},page{};std::string text;
    bool accepts(std::size_t ordinal)const{return ordinal/pageSize==page;}
    std::string encode()const{return group?"\x1fOGP"+std::to_string(group)+":"+std::to_string(page)+":"+text:text;}
    static Filter decode(const std::string& s){
        Filter f{0,0,s};if(!s.starts_with("\x1fOGP"))return f;
        auto a=s.find(':',4),b=s.find(':',a+1);if(a==s.npos||b==s.npos)return f;
        auto num=[](std::string v){unsigned x=0;for(auto c:v){if(c<'0'||c>'9'||x>99999)return 0u;x=x*10+c-'0';}return x;};
        auto g=num(s.substr(4,a-4));if(!g||g>15)return f;return {g,num(s.substr(a+1,b-a-1)),s.substr(b+1)};
    }
};
}
