#include "breath_scheduler.hpp"
#include <iostream>
#include <map>
#include <stdexcept>
using namespace atlantis::research;
static void check(bool ok, const char* msg) {
    if (!ok) throw std::runtime_error(msg);
}
int main() {
    unsigned passed = 0;
    {
        BreathScheduler s(2,1000,500);
        s.add_citizen("a"); s.add_citizen("b"); s.add_citizen("c");
        auto a=s.dispatch(0,42);
        check(a.size()==2 && a[0].citizen=="a" && a[1].citizen=="b","capacity/order");
        check(a[0].observed_revision==42 && s.dispatch(1,43).empty(),"revision/capacity");
        check(s.finish(100,"a",a[0].ticket)==Finish::eligible_for_validation,"finish");
        auto c=s.dispatch(100,44);
        check(c.size()==1 && c[0].citizen=="c","no global head-of-line blocking");
        check(s.finish(101,"a",a[0].ticket)==Finish::unknown && s.in_flight()==2,"duplicate");
        ++passed;
    }
    {
        BreathScheduler s(1,100,250); s.add_citizen("slow"); s.add_citizen("next");
        auto a=s.dispatch(0,1).at(0);
        check(s.request_expired_cancellations(249).empty(),"early timeout");
        check(s.request_expired_cancellations(250).size()==1,"timeout");
        check(s.request_expired_cancellations(251).empty(),"cancel only once");
        check(s.dispatch(300,2).empty() && s.in_flight()==1,"no unsafe slot reuse");
        check(s.finish(400,a.citizen,a.ticket)==Finish::expired,"late discarded");
        auto b=s.dispatch(400,2).at(0);
        check(b.citizen=="next" && b.ticket!=a.ticket,"fairness after timeout");
        check(s.finish(401,a.citizen,a.ticket)==Finish::unknown,"old ticket");
        ++passed;
    }
    {
        BreathScheduler s(1,1000,100);
        s.add_citizen("x");
        auto a=s.dispatch(0,0).at(0);
        check(s.finish(100,"x",a.ticket)==Finish::expired,"deadline without poll");
        check(s.dispatch(999,1).empty(),"cadence");
        check(s.dispatch(1000,1).size()==1,"next due");
        ++passed;
    }
    {
        BreathScheduler s(1,100,10000);
        s.add_citizen("x");
        auto a=s.dispatch(0,0).at(0);
        check(s.finish(500,"x",a.ticket)==Finish::eligible_for_validation,"slow finish");
        auto b=s.dispatch(500,1);
        check(b.size()==1 && s.dispatch(500,1).empty(),"no backlog");
        check(s.finish(510,"x",b[0].ticket)==Finish::eligible_for_validation,"second finish");
        check(s.dispatch(599,2).empty() && s.dispatch(600,2).size()==1,"no catchup burst");
        ++passed;
    }
    {
        BreathScheduler s(1,100,100);
        s.add_citizen("a",20);
        bool dup=false,back=false,invalid=false;
        try{s.add_citizen("a");}catch(const std::invalid_argument&){dup=true;}
        try{BreathScheduler bad(0,1,1);}catch(const std::invalid_argument&){invalid=true;}
        check(s.dispatch(19,0).empty(),"first due");
        try{(void)s.dispatch(18,0);}catch(const std::invalid_argument&){back=true;}
        check(dup&&back&&invalid,"invalid input checks");
        check(s.dispatch(20,0).size()==1,"valid dispatch");
        ++passed;
    }
    {
        BreathScheduler s(2,1000,900);
        for(int i=0;i<8;++i) s.add_citizen("c"+std::to_string(i));
        std::vector<std::pair<Tick,Lease>> running;
        std::map<std::string,unsigned> starts;
        std::size_t peak=0;
        for(Tick now=0;now<10000;now+=10){
            for(auto it=running.begin();it!=running.end();){
                if(it->first<=now){
                    check(s.finish(now,it->second.citizen,it->second.ticket)==Finish::eligible_for_validation,"simulation finish");
                    it=running.erase(it);
                }else ++it;
            }
            for(auto& l:s.dispatch(now,now/10)){
                ++starts[l.citizen];
                running.emplace_back(now+100,l);
            }
            peak=std::max(peak,s.in_flight());
            check(peak<=2,"simulation capacity");
        }
        check(starts.size()==8,"all citizens served");
        unsigned total=0;
        for(auto& [id,n]:starts){check(n==10,"fair cadence");total+=n;}
        std::cout<<"SIMULATION citizens=8 starts="<<total<<" peak_in_flight="<<peak
                 <<" simulated_ms=10000 service_ms=100\n";
        ++passed;
    }
    std::cout<<"PASS "<<passed<<" scheduler scenarios\n";
}
