#define BOMBER_INPUT_TEST
#include "../src/main.cpp"
#include "item_icons.hpp"
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>

// [01] Calls the production key-message handler without injecting desktop input.
static int passed=0,failed=0;
static void require(bool condition,const char* message="control assertion failed") {
    if(!condition)throw std::runtime_error(message);
}
static bool closeTo(float a,float b){return std::abs(a-b)<.002f;}
static void test(const char* name,const std::function<void()>& body) {
    try {body();++passed;std::cout<<"[PASS] "<<name<<'\n';}
    catch(const std::exception& error){++failed;std::cout<<"[FAIL] "<<name<<": "<<error.what()<<'\n';}
    application=nullptr;
}
static void down(int key,LPARAM flags=0){windowProcedure(nullptr,WM_KEYDOWN,WPARAM(key),flags);}
static void up(int key){windowProcedure(nullptr,WM_KEYUP,WPARAM(key),0);}
static void frame(Application& app) {
    app.commands();
    for(int tick=0;tick<2;++tick)if(!app.frozen())app.game.update(FixedStep,app.input(tick==0));
    app.pressed.fill(false);
}
static void tap(Application& app,int key,LPARAM flags=0) {
    down(key,flags);frame(app);up(key);frame(app);
}
static void arena(Application& app) {
    application=&app;app.start();app.view.readyTime=0;
    app.game.enemies.clear();app.game.items.clear();app.game.bombs.clear();app.game.flames.clear();
    app.game.tiles.fill(Tile::Floor);
    for(int y=0;y<Height;++y)for(int x=0;x<Width;++x)
        if(x==0||y==0||x==Width-1||y==Height-1)app.game.setTile({x,y},Tile::Hard);
    for(auto& player:app.game.players)player.invincible=1000;
}

// [02] Single-player home/stage flow, arrow movement and modal command handling.
int main() {
    test("C01 Space starts STAGE 1 and skips ready without planting a bomb",[]{
        Application app;application=&app;
        require(app.view.menu&&app.game.stage==1);
        tap(app,'2');require(app.view.menu&&app.game.players.size()==1);
        tap(app,VK_SPACE);
        require(!app.view.menu&&app.view.readyTime>0&&app.frozen());
        require(app.game.bombs.empty()&&closeTo(app.game.elapsed,0));
        tap(app,VK_SPACE);
        require(app.view.readyTime==0&&!app.frozen()&&app.game.bombs.empty());
        tap(app,VK_SPACE);require(app.game.bombs.size()==1);
    });
    test("C02 all four arrow keys move exactly one cell",[]{
        Application app;arena(app);
        const int keys[]={VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT};
        const Direction directions[]={Direction::Up,Direction::Down,Direction::Left,Direction::Right};
        for(int index=0;index<4;++index) {
            auto& player=app.game.players[0];player.x=player.y=5.5f;player.target={5,5};
            player.travel=player.direction=Direction::None;app.buffered.fill(Direction::None);
            tap(app,keys[index]);for(int i=0;i<45;++i)frame(app);
            Cell target=offset({5,5},directions[index%4]);
            require(closeTo(player.x,target.x+.5f)&&closeTo(player.y,target.y+.5f),"solo key did not move exactly one cell");
        }
    });
    test("C03 held arrow movement stays continuous at three cells per second",[]{
        Application app;arena(app);auto& player=app.game.players[0];
        player.x=player.y=5.5f;player.target={5,5};
        down(VK_RIGHT);for(int i=0;i<60;++i)frame(app);up(VK_RIGHT);
        for(int i=0;i<30;++i)frame(app);
        require(closeTo(player.x,8.5f)&&closeTo(player.y,5.5f));
    });
    test("C04 WASD and former second-player controls have no game action",[]{
        Application app;arena(app);auto& player=app.game.players[0];
        player.x=player.y=5.5f;player.target={5,5};
        for(int key:{'W','A','S','D'}) {
            tap(app,key);for(int i=0;i<45;++i)frame(app);
            require(closeTo(player.x,5.5f)&&closeTo(player.y,5.5f));
        }
        tap(app,VK_RETURN);tap(app,VK_CONTROL,LPARAM(1)<<24);tap(app,VK_SHIFT);
        require(app.game.bombs.empty()&&player.selected==BombKind::Normal&&app.game.players.size()==1);
    });
    test("C05 help ranking and sound commands follow their displayed keys",[]{
        Application app;arena(app);app.game.score=321;
        tap(app,'H');require(app.view.help&&app.frozen());
        down('H',LPARAM(1)<<30);frame(app);up('H');require(app.view.help,"OS key repeat toggled help");
        tap(app,'R');require(app.view.ranking&&!app.view.help);
        tap(app,'H');require(app.view.ranking&&!app.view.help);
        tap(app,VK_RETURN);require(!app.view.ranking&&!app.view.help&&app.game.score==321);
        tap(app,VK_F1);require(app.view.help);
        tap(app,VK_ESCAPE);require(!app.view.help&&!app.view.menu);
        tap(app,'R');require(app.view.ranking&&app.game.score==321);
        tap(app,VK_TAB);require(app.view.ranking);
        tap(app,VK_RETURN);require(!app.view.ranking);
        tap(app,'M');require(app.view.muted);tap(app,'N');require(!app.view.muted);
        tap(app,VK_ESCAPE);require(app.view.menu&&app.game.stage==1&&app.game.score==0);
    });
    test("C06 Space and Enter advance stages with all upgrades and item badges reset",[]{
        Application app;arena(app);app.game.lives=2;app.game.score=321;
        for(int stage=2;stage<=3;++stage) {
            auto& player=app.game.players[0];player.range=4;player.capacity=3;player.speedLevel=2;
            player.fireItemsCollected=3;player.bombItemsCollected=2;player.speedItemsCollected=2;
            player.selected=BombKind::Remote;
            app.game.phase=Phase::StageClear;tap(app,stage==2?VK_SPACE:VK_RETURN);
            require(app.game.stage==stage&&app.view.readyTime>0);
            require(player.range==1&&player.capacity==1&&player.speedLevel==0);
            require(player.fireItemsCollected==0&&player.bombItemsCollected==0&&player.speedItemsCollected==0);
            require(player.selected==BombKind::Normal);
            require(app.game.score==321&&app.game.lives==2&&app.game.bombs.empty());
            tap(app,VK_RETURN);require(app.view.readyTime==0&&app.game.bombs.empty());
        }
    });
    test("C07 Space after game over resets lives and range for the new stage-one run",[]{
        Application app;arena(app);app.game.phase=Phase::GameOver;app.game.lives=0;
        app.game.score=999;app.game.players[0].range=2;tap(app,VK_SPACE);
        require(app.game.stage==1&&app.game.lives==3&&app.game.score==0&&app.game.players[0].range==1);
        require(app.view.readyTime>0&&app.game.bombs.empty());
    });
    test("C08 Q Space and E retain single-player remote bomb controls",[]{
        Application app;arena(app);
        tap(app,'Q');tap(app,'Q');require(app.game.players[0].selected==BombKind::Remote);
        tap(app,VK_SPACE);require(app.game.bombs.size()==1&&app.game.bombs[0].owner==0);
        app.game.players[0].invincible=0;tap(app,'E');
        require(app.game.bombs.empty()&&app.game.lives==2);
    });
    test("C09 arrow taps can leave a bomb placed with Space but cannot reenter it",[]{
        Application app;arena(app);auto& player=app.game.players[0];
        player.x=player.y=5.5f;player.spawn=player.target={5,5};
        tap(app,VK_SPACE);require(app.game.bombs.size()==1);
        tap(app,VK_RIGHT);for(int i=0;i<22;++i)frame(app);
        require(closeTo(player.x,6.5f)&&closeTo(player.y,5.5f));
        for(int attempt=0;attempt<2;++attempt) {
            tap(app,VK_LEFT);for(int i=0;i<22;++i)frame(app);
            require(closeTo(player.x,6.5f)&&closeTo(player.y,5.5f));
            require(app.game.bombs.size()==1&&app.game.lives==3);
        }
    });
    test("C10 V has no action on home gameplay help ranking pause or stage ready",[]{
        for(int screen=0;screen<6;++screen) {
            Application app;arena(app);
            if(screen==0)app.view.menu=true;
            if(screen==2)app.view.help=true;
            if(screen==3)app.view.ranking=true;
            if(screen==4)app.game.togglePause();
            if(screen==5)app.view.readyTime=1.2f;
            for(int press=0;press<4;++press)tap(app,'V');
            require(app.view.menu==(screen==0)&&app.view.help==(screen==2)&&app.view.ranking==(screen==3));
            require(app.game.phase==(screen==4?Phase::Paused:Phase::Playing));
            require((app.view.readyTime>0)==(screen==5));
            require(app.game.bombs.empty()&&app.game.lives==3&&app.game.score==0);
        }
    });
    test("C11 canvas keeps its aspect ratio in native wide tall and restored windows",[]{
        struct SizeCase {int width,height;Viewport expected;};
        const SizeCase cases[]={
            {1280,900,{0,0,1280,900}},
            {1920,1080,{192,0,1536,1080}},
            {1024,768,{0,24,1024,720}},
            {1080,1440,{0,340,1080,759}},
            {1280,900,{0,0,1280,900}}
        };
        for(const auto& size:cases) {
            auto viewport=fitViewport(size.width,size.height);
            require(viewport.x==size.expected.x&&viewport.y==size.expected.y);
            require(viewport.width==size.expected.width&&viewport.height==size.expected.height);
        }
    });
    test("C12 letterboxing stays centered and bounded including minimized windows",[]{
        for(int width:{-1,0,1,640,1000,1280,1920,3840})
        for(int height:{-1,0,1,480,740,900,1080,2160}) {
            auto viewport=fitViewport(width,height);
            const int clientWidth=std::max(width,1),clientHeight=std::max(height,1);
            require(viewport.width>0&&viewport.height>0&&viewport.x>=0&&viewport.y>=0);
            require(viewport.x+viewport.width<=clientWidth&&viewport.y+viewport.height<=clientHeight);
            require(std::abs(2*viewport.x+viewport.width-clientWidth)<=1);
            require(std::abs(2*viewport.y+viewport.height-clientHeight)<=1);
            require(viewport.width==clientWidth||viewport.height==clientHeight);
            require(std::abs(viewport.width*CanvasHeight-viewport.height*CanvasWidth)<CanvasWidth);
        }
    });
    test("C13 game overs intermediate clears and practice never create ranking records",[]{
        Application app;
        auto directory=std::filesystem::current_path()/("ranking-excluded-"+
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".tmp");
        require(std::filesystem::create_directory(directory));app.directory=directory;
        auto file=directory/"scores.tsv";
        for(int stage=1;stage<=3;++stage)for(auto phase:{Phase::GameOver,Phase::StageClear}) {
            app.game.stage=stage;app.game.phase=phase;app.record();
            require(!app.recorded&&!std::filesystem::exists(file));
        }
        app.game.phase=Phase::Victory;
        for(int stage=1;stage<=2;++stage) {
            app.game.stage=stage;app.record();require(!app.recorded&&!std::filesystem::exists(file));
        }
        app.game.stage=3;app.game.practice=true;app.record();
        require(!app.recorded&&!std::filesystem::exists(file));std::filesystem::remove(directory);
    });
    test("C14 a final clear records its score and timestamp once and new runs can record again",[]{
        Application app;arena(app);
        auto directory=std::filesystem::current_path()/("ranking-cleared-"+
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".tmp");
        require(std::filesystem::create_directory(directory));app.directory=directory;
        auto file=directory/"scores.tsv";
        auto clearFinalStage=[&] {
            app.game.stage=3;app.game.enemies.clear();app.game.exitRevealed=true;
            app.game.setTile(app.game.exit,Tile::Floor);
            app.game.players[0].x=app.game.exit.x+.5f;app.game.players[0].y=app.game.exit.y+.5f;
            app.game.resolveContacts();require(app.game.phase==Phase::Victory);app.record();
        };
        app.game.score=2500;clearFinalStage();
        auto rows=readScores(file);require(app.recorded&&rows.size()==1&&rows[0].score==4100);
        require(rows[0].stage==3&&rows[0].clearedAt.size()==19&&app.view.ranks.size()==1);
        require(app.view.ranking&&!app.view.menu&&!app.view.help&&app.view.readyTime==0);
        require(app.game.stage==3&&app.game.phase==Phase::Victory&&app.game.score==4100);
        require(app.view.latestClear&&app.view.latestClear->score==4100&&app.view.latestClearRank==0);
        tap(app,VK_SPACE);tap(app,VK_ESCAPE);
        require(app.view.ranking&&app.game.stage==3&&app.game.score==4100);
        tap(app,VK_RETURN);
        require(!app.view.ranking&&app.game.stage==3&&app.game.phase==Phase::Victory);
        const auto timestamp=rows[0].clearedAt;
        {std::ifstream in(file);std::string line;std::getline(in,line);require(line=="4100\t3\t1\t"+timestamp);}
        app.game.score=9999;app.record();rows=readScores(file);
        require(rows.size()==1&&rows[0].score==4100&&rows[0].clearedAt==timestamp);
        app.start();require(!app.view.latestClear&&app.view.latestClearRank==-1);
        clearFinalStage();rows=readScores(file);
        require(rows.size()==2&&rows[0].score==4100&&rows[1].score==1600);
        require(app.view.ranking&&app.view.latestClearRank==1&&app.game.stage==3);
        std::filesystem::remove(file);std::filesystem::remove(directory);
    });
    test("C15 home ranking exits only with Enter and N M set sound explicitly",[]{
        Application app;application=&app;
        tap(app,VK_TAB);require(app.view.menu&&!app.view.ranking);
        tap(app,'R');require(app.view.menu&&app.view.ranking&&app.frozen());
        const int keys[]={'R',VK_TAB,VK_ESCAPE,'H',VK_F1,VK_F2,VK_F3,VK_F4,VK_SPACE,VK_RIGHT};
        for(int key:keys) {
            tap(app,key);
            require(app.view.menu&&app.view.ranking&&!app.view.help&&app.game.stage==1);
            require(app.game.bombs.empty()&&closeTo(app.game.elapsed,0));
        }
        tap(app,'M');require(app.view.muted&&app.view.ranking);
        tap(app,'M');require(app.view.muted&&app.view.ranking);
        tap(app,'N');require(!app.view.muted&&app.view.ranking);
        tap(app,'N');require(!app.view.muted&&app.view.ranking);
        tap(app,VK_RETURN);
        require(app.view.menu&&!app.view.ranking&&!app.view.help);
        require(app.game.bombs.empty()&&closeTo(app.game.elapsed,0));
    });
    test("C16 closing ranking consumes Enter and simultaneous Space in every game phase",[]{
        for(auto phase:{Phase::Playing,Phase::StageClear,Phase::Victory,Phase::Paused,Phase::GameOver})
        for(float ready:{0.f,1.2f}) {
            Application app;arena(app);app.game.phase=phase;app.game.score=321;
            app.game.stage=phase==Phase::Victory?3:1;app.view.readyTime=ready;
            const int stage=app.game.stage;
            tap(app,'R');require(app.view.ranking);
            down(VK_SPACE);down(VK_RETURN);frame(app);
            up(VK_SPACE);up(VK_RETURN);frame(app);
            require(!app.view.ranking&&!app.view.menu);
            require(app.game.phase==phase&&app.game.stage==stage&&app.game.score==321);
            require(closeTo(app.view.readyTime,ready)&&app.game.bombs.empty());
            tap(app,VK_RETURN,LPARAM(1)<<30);
            require(app.game.phase==phase&&app.game.stage==stage&&closeTo(app.view.readyTime,ready));
            if(phase==Phase::Playing&&ready==0) {
                tap(app,VK_SPACE);require(app.game.bombs.size()==1);
            }
        }
    });
    test("C17 only this clear is selected among ties and outside the top ten",[]{
        Application app;arena(app);
        auto directory=std::filesystem::current_path()/("ranking-highlight-"+
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".tmp");
        require(std::filesystem::create_directory(directory));app.directory=directory;
        auto file=directory/"scores.tsv";
        require(saveScore(file,{8000,3,1,"2026-11-30 12:00:00"}));
        for(int i=0;i<2;++i)require(saveScore(file,{5000,3,1,"2026-11-30 12:00:00"}));
        app.game.stage=3;app.game.phase=Phase::Victory;app.game.score=5000;app.record();
        require(app.view.ranking&&app.view.latestClearRank==3&&app.view.ranks.size()==4);
        require(app.view.latestClear&&app.view.ranks[3].clearedAt==app.view.latestClear->clearedAt);
        {std::ofstream out(file);for(int i=0;i<10;++i)out<<"5000\t3\t1\t2026-11-30 12:00:00\n";}
        app.start();app.game.stage=3;app.game.phase=Phase::Victory;app.game.score=5000;app.record();
        require(app.view.ranking&&app.view.ranks.size()==10&&app.view.latestClearRank==-1);
        require(app.view.latestClear&&app.view.latestClear->score==5000&&app.game.stage==3);
        std::filesystem::remove(file);std::filesystem::remove(directory);
    });
    test("C18 save failure still opens final scores without resetting the completed game",[]{
        Application app;arena(app);
        app.directory=std::filesystem::current_path()/("ranking-unwritable-"+
            std::to_string(std::chrono::steady_clock::now().time_since_epoch().count())+".tmp");
        app.game.stage=3;app.game.phase=Phase::Victory;app.game.score=4321;
        app.view.help=true;app.view.readyTime=1.2f;app.pressed[VK_SPACE]=true;
        app.record();require(app.recorded&&app.view.ranking&&!app.view.help&&app.view.readyTime==0);
        require(app.view.latestClear&&app.view.latestClear->score==4321&&app.view.latestClearRank==-1);
        require(app.view.ranks.empty()&&!app.game.notice.empty()&&!std::filesystem::exists(app.directory));
        frame(app);tap(app,VK_RETURN);
        require(!app.view.ranking&&app.game.stage==3&&app.game.phase==Phase::Victory&&app.game.score==4321);
    });
    test("C19 supplied Fire Bomb and Speed PNGs are embedded with their distinct colors",[]{
        ItemIconImages images;require(loadItemIconImages(images));
        for(int kind=0;kind<3;++kind) {
            require(images[kind].size()==ItemIconSize*ItemIconSize*4);
            int accentPixels=0;
            for(size_t at=0;at<images[kind].size();at+=4) {
                const int r=images[kind][at],g=images[kind][at+1],b=images[kind][at+2];
                if(images[kind][at+3]>200&&((kind==0&&r>g+50&&r>b+50)||
                    (kind==1&&b>r+50&&b>g+50)||(kind==2&&g>r+30&&g>b+30)))++accentPixels;
            }
            require(accentPixels>100);
            const auto shaded=shadeItemIcon(images[kind]);
            require(shaded.size()==images[kind].size()&&shaded!=images[kind]);
            require(shaded[3]==0,"transparent corner became opaque");
        }
        require(images[0]!=images[1]&&images[1]!=images[2]);
    });
    test("C20 icon lighting adds directional shading specular reflection and a transparent shadow",[]{
        IconPixels card(ItemIconSize*ItemIconSize*4,0);
        for(int y=8;y<56;++y)for(int x=8;x<56;++x) {
            const int at=(y*ItemIconSize+x)*4;
            card[at]=card[at+1]=card[at+2]=128;card[at+3]=255;
        }
        const auto shaded=shadeItemIcon(card);int darkest=255,brightest=0;
        for(int y=8;y<56;++y)for(int x=8;x<56;++x) {
            const int at=(y*ItemIconSize+x)*4;
            darkest=std::min(darkest,int(shaded[at]));brightest=std::max(brightest,int(shaded[at]));
            require(shaded[at+3]==255);
        }
        require(darkest<128&&brightest>128);
        require(shaded[(12*ItemIconSize+12)*4]>shaded[(51*ItemIconSize+51)*4]);
        require(shaded[(56*ItemIconSize+56)*4+3]>0&&shaded[3]==0);
    });
    std::cout<<passed<<" controls passed, "<<failed<<" failed\n";
    return failed?1:0;
}
