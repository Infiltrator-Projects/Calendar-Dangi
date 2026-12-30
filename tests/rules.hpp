// SPDX-License-Identifier: GPL-3.0-or-later
// Independent forward enumeration. See docs/GUIDE.pdf for epochs and sources.

template<class Append> void construct(Append add) {
    std::ifstream table("docs/reference/almanac.txt");
    int j,y,m,x,len;
    while(table>>j>>y>>m>>x>>len){
        REQUIRE(len==29 || len==30);
        REQUIRE(x==0 || x==1);
        add(j,y,m,len,0,x==1);
    }
    REQUIRE(table.eof());
}
F fields(Period a,int d) {
    F f{a.year,a.month,d+base,a.aux,a.special};
    f.year=1+(a.year-1864)%60;
    f.auxiliary=76+int((a.year-1864)/60);
    return f;
}
I year_target([[maybe_unused]] const std::vector<Period>& v,I i,int delta) {
    const auto &a=v[i];
    for(int alt=0;alt<=(a.special?1:0);++alt){
        for(I k=i+delta;k>=0 && k<I(v.size()) && std::abs(k-i)<=16;k+=delta) {
            if(v[k].year==a.year+delta+(alt && a.month==12) &&
               v[k].month==(alt?a.month%12+1:a.month) &&
               v[k].special==(a.special && !alt)) return k;
        }
    }
    return -1;
}
