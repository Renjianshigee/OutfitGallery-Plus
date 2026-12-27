#pragma once
#include <set>
#include <string>
#include <fstream>
#include <filesystem>
#include <vector>
namespace Gallery::Plus {
struct Scope {
    std::string single;
    bool checked{};
    std::set<std::string> names;
    bool accepts(const std::string& owner,const std::string& winner)const{
        if(checked)return names.contains(owner)||names.contains(winner);
        return single.empty()||single==owner||single==winner;
    }
    void load(const std::string& file){
        names.clear();single.clear();std::ifstream f(file);
        checked=bool(f);std::string p;
        while(std::getline(f,p))if(!p.empty())names.insert(p);
    }
    bool update(const std::string& file,const std::string& p,bool enabled){
        auto next=names;
        if(p.empty())next.clear();else if(enabled)next.insert(p);else next.erase(p);
        std::ofstream out(file+".tmp",std::ios::trunc);
        for(const auto& s:next)out<<s<<'\n';
        out.close();if(!out)return false;
        std::error_code ec;std::filesystem::rename(file+".tmp",file,ec);
        if(ec)return false;
        names.swap(next);checked=true;single.clear();return true;
    }
};
}
