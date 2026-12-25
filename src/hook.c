#pragma clang section text=".text.hook"
typedef short s16; typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct S { int act, tx, ty, mode, rdown, moved, cnt, hold, prx, pry, ox, oy, bx, by, since, was, kind, n, wi;
           int f[2], ramp, lost, flk, near, view; u8*tgt; int a, pe, bn, qx, qy, eat, lk;
           /* touch-only screens (gunship): boxes found, selection */ int cap, np, ph, ct, act2, wait, cx, cy, sel, keep;
           /* boxes; in play, when there are none: how far the aim is off the locked target, and since when the stick is tilted */
           union { u8 box[24][4]; struct { int unused[21], off[2], rise; }; };
           /* where the app's pen should be by now, 1/256 pixel */ int q[2], drag, sure; };
#define st ((struct S*)STATE)
/* A program on a computer can write the controller here instead of pretending to be a pen (see docs/DESIGN.md).
   live: refreshed by the program, counted down by us; x,y: touch point of a pressed button, x<0 = none;
   r: right stick, 1/256 pen pixel per game step, 3584 = all the way */
struct M { volatile int live; volatile s16 x,y; volatile int r[2]; };
#define pad ((struct M*)(STATE+0x120))
#define B(a) (*(volatile u8*)(a))
#define H(a) (*(volatile u16*)(a))
#define W(a) (*(volatile int*)(a))
#define LOCAL ((u8*)(0x020DA714+0xF30*B(0x020D9CB8)))
#define OWNED H(LOCAL+0x4d2)
#define NET (B(0x020E4A04)==14)
#define BOX B(0x020DE654)            /* a message is up: scan text, notice, yes/no */
#define LONG (H(0x020D8BD4)>2) /* the last game step took three screen refreshes instead of two */
#define fdot ((int(*)(int*,int*))0x02080e7c)
#define flen ((int(*)(int*))0x02080d78)
#define fnorm ((void(*)(int*,int*))0x02080c38)
#define fdiv ((int(*)(int,int))0x02080b34)
#define fsqrt ((int(*)(int))0x02080ac8)
#define equip ((int(*)(u8*,int,int))0x0200c5fc) /* the game's own weapon switch; 0 = not owned or no ammo */
#define wall ((int(*)(int,int,int,int,int,int,int,int*,int,int))0x021188ec)
/* top speeds, 1/4096 degree per game step (30 a second), before the game's own sensitivity option (1.2) */
#define MAXX 25980
#define MAXY 15604
#define STOP 5120
#define NUDGE 36864 /* most the aim can be moved off a locked target: 9 degrees */
#define FLICK 4      /* game steps */
enum { PASS, AIM, BTN };
enum { OTHER, SCAN, NEXT, MISS, BEAM, WPN };
static inline int ab(int a){ return a<0?-a:a; }
__attribute__((section(".text.hook"),naked)) void entry(void){ __asm__("b hook\n"); }
__attribute__((section(".text.hook"),naked)) void inject(void){
  /* bit 32 = "double tap", which jumps: never for us, the pen here is a stick or a button */
  __asm__("mov r6,r4\n ldr r1,2f\n ldrb r1,[r1]\n cmp r1,r5\n bxne lr\n ldrb r1,[r7,#0x34]\n bic r1,r1,#32\n strb r1,[r7,#0x34]\n"
          "ldr r0,1f\n ldr r1,[r0]\n cmp r1,#0\n bxeq lr\n"
          "ldr r1,[r0,#4]\n strh r1,[r7,#42]\n ldr r1,[r0,#8]\n strh r1,[r7,#44]\n mov r1,#40\n strh r1,[r7,#50]\n bx lr\n"
          "1: .word %c0\n2: .word 0x020D9CB8\n" :: "i"(STATE));
}
/* at 0x0202433C: r4 = turn left/right, r6 = look up/down, r10 = player */
__attribute__((section(".text.hook"),naked)) void turn(void){
  __asm__("stmdb sp!,{r1-r4,r6,lr}\n add r1,sp,#12\n mov r0,r10\n bl aim\n mov r0,r10\n ldmia sp!,{r1-r4,r6,pc}\n");
}
/* at 0x0202436C, right after the game has turned the aim: point the camera the same way in the same step. The game lets it
   trail behind, and the crosshair, drawn where the aim is, then slides about with every correction. */
__attribute__((section(".text.hook"),used)) int follow(u8*p){
  int i; if(p==LOCAL && st->act && H(p+0xda) && !(W(p+0x4c4)&0xe00)) for(i=0;i<12;i+=4) W(p+0x4c+i)=W(p+0x9c+i);
  return W(p+0x4c4);
}
__attribute__((section(".text.hook"),naked)) void turned(void){ __asm__("mov r0,r10\n b follow\n"); }
/* lock-on is for the story and for matches where everyone else is a bot */
static int solo(void){ return B(0x020E78FC)==2 || (B(0x020E7902) && B(0x020E7902)+1==B(0x020E78FF)); }
static int wants(u8*p){ return solo() && !(H(0x04000130)&0x100) && H(p+0xda) && p[0x4ce]!=4 && !(W(p+0x4c4)&0xe00); }
/* middle of a target, 0 if it can't be one */
static int spot(u8*me,u8*e,int*o){
  int t=H(e), i, *v;
  if(t==23){
    /* alive, can be shot and hurt right now; seen, or a weak point the game never marks as seen
       (Cretaphid crystal, Gorea arms and seals, Slench eye, hit zones); not Gorea's bodies, which take no damage */
    int k=e[0x1a], f=H(e+0x18);
    if(!H(e+0x110) || (f&0x48)!=0x40 || k==24 || k==31) return 0;
    if(!(f&1) && (k<21 || k>50 || !(0x20200921u>>(k-21)&1))) return 0;
    t=W(e+0xcc); v=(int*)(e+(t==2?0xd0:t==1?0xdc:0x4c));
    for(i=0;i<3;i++){ o[i]=v[i]; if(t==1) o[i]+=(W(e+0xd0+4*i)>>6)*(W(e+0xec)>>6)>>1; }
    return 1;
  }
  if(t!=25 || e==me || !H(e+0xda) || e[0x4bc]<8 || e[0x4ad]==me[0x4ad]) return 0;
  v=(int*)(e+0x1c); for(i=0;i<3;i++) o[i]=v[i];
  if(!(W(e+0x4c4)&0x200)) o[1]+=1400;
  return 1;
}
/* nothing solid between the eye and just in front of the target */
static int clear(u8*me,int*o){
  int r[20],d[3],i,q; int*c=(int*)(me+0x55c);
  for(i=0;i<3;i++) d[i]=o[i]-c[i];
  q=flen(d); if(q<STOP+400) return 1;
  q=fdiv(q-STOP,q); for(i=0;i<3;i++) d[i]=c[i]+(d[i]*q>>12);
  return !wall(0,c[0],c[1],c[2],d[0],d[1],d[2],r,1,0x4000);
}
/* best target near the crosshair; to = where the stick points when switching: the nearest one that way */
static u8*find(u8*me,u8*not,int*to,int lim){
  int*c=(int*)(me+0x55c),*g=(int*)(me+0x9c); int o[3],n[3],i,j,k,best=to?1<<30:lim; u8*e=me,*b=0;
  for(k=0;k<250;k++){
    e=*(u8**)(e+0x14); if(e==me || (u32)e-0x02000000u>=0x400000u) break;
    if(e==not || !spot(me,e,o)) continue;
    for(i=0;i<3;i++) n[i]=o[i]-c[i];
    int q=flen(n); if(q>50<<12 || q<2000) continue;
    fnorm(n,n);
    i=4096-fdot(n,g);
    if(to){
      if(i>lim) continue;
      j=(n[2]*g[0]-n[0]*g[2])>>12; q=g[1]-n[1]; /* right and down of the crosshair */
      i=j*to[0]+q*to[1]; j=ab(j*to[1]-q*to[0]);  /* along the stick, and beside it */
      if(i<=0 || j>i+(i>>1)) continue;
      i+=2*j;
    } else i+=q>>11; /* angle first, then distance */
    if(i<best && clear(me,o)){ best=i; b=e; }
  }
  st->near=best; return b;
}
static int angle(int s,int c){ /* atan2 in 1/4096 degree */
  int a=ab(s), r, v;
  if(c<=0) v=90<<12;
  else { int sw=a>c; r=sw?fdiv(c,a):fdiv(a,c); v=(r*(184320+(64061*(4096-r)>>12)))>>12; if(sw) v=(90<<12)-v; }
  return s<0?-v:v;
}
/* follow a locked target: three quarters of a small gap each step, so a jittery target shakes the view less than itself */
static int ease(int e){ int v=ab(e)>12288?e/2+(e<0?-3072:3072):e*3/4; return v>40960?40960:v<-40960?-40960:v; }
__attribute__((section(".text.hook"),used)) void aim(u8*p,int*a){
  struct S*s=st; int u[2],o[3],n[3],i,m,k; if(p!=LOCAL) return;
  if(!s->act){ s->tgt=0; return; }
  u[0]=s->f[0]*1170>>10; u[1]=s->f[1]*1365>>10;
  m=ab(u[0])>ab(u[1])?ab(u[0]):ab(u[1]); if(m<(s->flk==2?400:900)) s->flk=0;
  if(m<250) s->rise=0; else if(s->rise<99) s->rise++; /* how long the stick has been off the middle: a flick is quick */
  if(!wants(p) || (p[0x850]&1)) s->tgt=0;
  else {
    if(s->tgt){ /* still there? */
      u8*e=p; for(k=0;k<250;k++){ e=*(u8**)(e+0x14); if(e==s->tgt || e==p || (u32)e-0x02000000u>=0x400000u) break; }
      if(e!=s->tgt || !spot(p,e,o)) s->tgt=0;
      else if(clear(p,o)) s->lost=0; else if(++s->lost>24) s->tgt=0;
    }
    /* a flick jumps to the next target that way; a slower push, or no target there, moves the aim off the middle of this one */
    if(s->tgt && m>1300 && !s->flk){ u8*b=s->rise<=FLICK?find(p,s->tgt,u,2048):0; s->flk=1; if(b){ s->tgt=b; s->lost=0; s->flk=2; } }
    if(!s->tgt){ s->tgt=find(p,0,0,760); s->lost=s->off[0]=s->off[1]=0; if(s->tgt) s->flk=2; } /* 2: the stick must come back first */
    if(s->tgt && spot(p,s->tgt,o)){
      int*c=(int*)(p+0x55c),*g=(int*)(p+0x9c); int z=W(0x020E7920+4*p[0x84d]);
      for(i=0;i<3;i++) n[i]=o[i]-c[i];
      fnorm(n,n);
      int hn=fsqrt((n[0]*n[0]+n[2]*n[2])>>12), hg=fsqrt((g[0]*g[0]+g[2]*g[2])>>12);
      for(i=0;i<2;i++){ k=u[i]*(i?8:10); if(k>NUDGE) k=NUDGE; if(k<-NUDGE) k=-NUDGE; s->off[i]+=((s->flk==2?0:k)-s->off[i])>>2; }
      a[0]=fdiv(ease(angle((n[0]*g[2]-n[2]*g[0])>>12,(n[0]*g[0]+n[2]*g[2])>>12)-s->off[0]),z);
      k=angle(n[1],hn)-angle(g[1],hg); if(B(0x020E7930+p[0x84d])) k=-k;
      a[1]=fdiv(ease(k-s->off[1]),z);
      return;
    }
  }
  /* free aim: fine near the middle, faster after holding it all the way over */
  if(m>6000) m=6000;
  if(ab(u[0])>3700){ if(s->ramp<12) s->ramp++; } else if(s->ramp) s->ramp-=s->ramp>1?2:1;
  k=2700+(1396*m>>12);
  i=0; if(m && solo()){ find(p,0,0,60); if(s->near<60) i=96; } /* a little drag when crossing an enemy, eased in and out */
  s->drag+=(i-s->drag)>>2; k=k*(256-s->drag)>>8;
  a[0]=-((u[0]*k>>12)*((MAXX+s->ramp*544)>>3)>>9);
  a[1]=-((u[1]*k>>12)*(MAXY>>3)>>9);
}
/* Y: missiles, and back to the weapon before. A: beam, then every special weapon. R1, R3: all of them. */
static void weapon(int k){
  u8*p=LOCAL; int w=p[0x4ce], i=w;
  if(k==MISS){
    if(w!=2) st->wi=w;
    if(!equip(p,w==2?st->wi:2,0) && w==2) equip(p,0,0);
    return;
  }
  if(k==BEAM && w==2) i=8;
  do { if(++i>8) i=0; if(i==w) return; } while((i==2 && k==BEAM) || !equip(p,i,0));
}
static void pen(volatile u16*p){
  struct S*s=st; int i, j[2]; u8*me=LOCAL;
  int x=(s16)p[0], y=(s16)p[1], down = p[2]==1 && !p[3];
  int stick = pad->live && (pad->r[0]|pad->r[1]) && NET;
  if(stick && !down){ x=128; y=96; down=1; }
  int ok = x>=126&&x<=130&&y>=136&&y<=139; /* the left stick's point */
  int in = down && x>=26 && x<=230 && y>=50 && y<=141;
  j[0]=x-s->prx; j[1]=y-s->pry;
  int out=down&&!in, kind=OTHER;
  if(out){ if(ab(x-128)<5&&ab(y-170)<7) kind=SCAN; 
    if(NET && H(me+0xda) && !me[0x84e] && !(W(me+0x4c4)&0xe00)){ /* alive, not scanning, not a ball */
      if(ab(x-232)<4&&ab(y-32)<5) kind=WPN;
      if(ab(y-28)<4){ if(ab(x-85)<4) kind=BEAM; if(ab(x-118)<4) kind=MISS; } } }
  if(s->mode==PASS){
    if(in && ok) kind=NEXT;
    if((kind || in) && !s->rdown){ s->mode=kind?BTN:AIM; s->kind=kind; s->n=0; s->moved=0; s->act=0; s->cnt=0; s->bx=s->ox=x; s->by=s->oy=y;
      s->f[0]=s->f[1]=s->sure=0; s->q[0]=x*256; s->q[1]=y*256;
      if(kind){ s->rdown=0; s->hold=9; goto btn; } s->hold=0; }
    s->rdown=down; s->prx=x; s->pry=y; s->act=0;
    return;
  }
  /* The app pushes its pen along in whole pixels, so its steps are uneven even when the stick is still. Keep our own idea
     of the pen's place (q) and speed (f), and correct them by what doesn't fit: less and less the longer it does fit.
     Steady aim, quick starts, dead stop on release. */
  if(stick){ for(i=0;i<2;i++) s->f[i]=pad->r[i]; s->rdown=in; s->prx=x; s->pry=y; s->hold=s->cnt=0; }
  else {
    int fresh=s->hold==9 || pad->live, lift=0;
    for(i=0;i<2;i++){
      s->q[i]+=s->f[i]; if(LONG) s->q[i]+=s->f[i]>>1;
      if(ab(s->q[i]-(i?96*256:128*256))>=(i?41*256:96*256)) lift=1; /* the app will move its grip about now */
    }
    if(in){
      int jump=!s->rdown || ab(j[0])>60 || ab(j[1])>60;
      j[0]=x*256; j[1]=y*256;
      if(fresh) s->f[0]=s->f[1]=0;
      if(fresh || jump){ s->q[0]=j[0]; s->q[1]=j[1]; }
      else for(i=0;i<2;i++){
        int e=j[i]-s->q[i], g=ab(e)*17>>8, v;
        if(ab(e)>1700) s->sure=0; /* the stick jumped */
        if(g>200) g=200; v=fdiv(475,s->sure+2)>>12; if(v<g) v=g;
        v=e*v>>8; s->q[i]+=v; v+=s->f[i];
        s->f[i]=v>3584?3584:v<-3584?-3584:v;
        s->q[i]+=(j[i]-s->q[i])*39>>8;
      }
      if(s->sure<60) s->sure++;
      s->prx=x; s->pry=y; s->rdown=1; s->hold=0; s->cnt=0;
    } else { /* pen lifted: a new grip (one step), a button, or a real stop */
      if(!pad->live && s->hold<(down||s->mode==BTN?4:lift?1:0)) s->hold++;
      else { s->hold=9; s->f[0]=s->f[1]=0; }
      s->rdown=0; s->cnt++;
    }
  }
  if(stick || ab(s->f[0])+ab(s->f[1])>100) s->moved=1;
  s->act=s->moved;
  s->tx=s->f[0]*5>>10; s->ty=s->f[1]*5>>10;
  /* what the pen does */
  if(s->mode==AIM){
    if(out){ s->mode=BTN; s->kind=kind; s->n=0; s->bx=x; s->by=y; goto lift; }
    if(!down && ((!s->moved && (!NET || BOX)) || s->cnt>10)){ /* in play, a quick flick stays one touch */
      s->mode=PASS; s->act=0; return; }
    if(in && !NET){ s->ox=x; s->oy=y; }
    p[0]=s->ox; p[1]=s->oy; p[2]=1; p[3]=0; return;
  }
btn:
  s->n++;
  if(s->kind>=MISS){ if(s->n==1) weapon(s->kind);
  } else if(s->kind==SCAN){ if(s->n<=24) goto press; }
  else if(s->kind==NEXT){ /* OK, then the next-page arrow; nothing at all without a message */
    if(NET && !BOX){ if(in && ok) goto lift; } /* only while it is held: must not stay in here, or every other button is dead */
    else {
      if(s->n==3) goto lift;
      if(s->n<=5){ s->bx=s->n<3?128:185; s->by=s->n<3?142:141; goto press; }
      if(down) goto lift; } }
  else { if(out){ s->bx=x; s->by=y; goto press; } if(s->n<=2) goto press; }
  if(s->kind!=OTHER && out) goto lift;
  if(in){ s->mode=AIM; s->ox=x; s->oy=y; } else { s->mode=PASS; s->rdown=0; }
lift:
  p[2]=0; p[3]=0;
  return;
press:
  p[0]=s->bx; p[1]=s->by; p[2]=1; p[3]=0;
}
#define PLAYING (B(0x020E4A04)==14)
#define MAP (B(0x020DE748)==3)       /* START screen */
#define QUIT (H(0x020DEA7E)==2)      /* its "Quit game?" question */
/* pressed buttons, on their way into the game: Thor A = confirm and B = back in menus */
__attribute__((section(".text.hook"),used)) u32 remap(u32 k){
  struct S*s=st;
  if(!PLAYING) return (k&~3u) | (k&1)<<1 | (s->eat==3?0:s->a);
  if(s->eat){ k&=~1u; if(s->eat==2) k|=8; } /* B closes the map; no jump out of a message */
  return k;
}
/* at 0x02029A30 */
__attribute__((section(".text.hook"),naked)) void keys(void){
  __asm__("stmdb sp!,{r1-r3,r12,lr}\n sub sp,sp,#4\n bl remap\n mov r0,r0,lsl #16\n add sp,sp,#4\n ldmia sp!,{r1-r3,r12,pc}\n");
}
/* The gunship's screens only know the pen. Every box on them is tested by the game's routine at 0x02103740,
   so a touch outside the screen makes the game list the boxes that are live right now. */
__attribute__((section(".text.hook"),used)) void note(int*r,int tx,int ty){
  struct S*s=st; int x=r[0]+255-tx, y=r[1]+255-ty; u8*b;
  if(s->np>=24 || r[2]<=0 || r[3]<=0 || x<0 || y<0 || x>250 || y>186) return;
  b=s->box[s->np++]; b[0]=x; b[1]=y; b[2]=x+r[2]>256?256-x:r[2]; b[3]=r[3];
}
__attribute__((section(".text.hook"),naked)) void probe(void){
  __asm__("stmdb sp!,{lr}\n ldr r12,1f\n ldr r12,[r12]\n cmp r12,#0\n beq 3f\n stmdb sp!,{r0-r2,lr}\n bl note\n ldmia sp!,{r0-r2,lr}\n3: ldr pc,2f\n"
          "1: .word %c0\n2: .word 0x02103744\n" :: "i"(STATE+__builtin_offsetof(struct S,cap)));
}
#define SHIP (B(0x020E4A04)==12)
static void corners(u8*b){ /* four corner marks around the chosen box, in the last four sprites */
  struct S*s=st; volatile u16*o=(volatile u16*)0x070007E0; volatile int*t=(volatile int*)0x06603F80; int i;
  if(b){ t[0]=t[1]=0x11111111; for(i=2;i<8;i++) t[i]=0x11; H(0x050007E2)=s->ct&8?0x7FFF:0x03FF; }
  for(i=0;i<4;i++){
    o[4*i]=b?((i&2?b[1]+b[3]-6:b[1]-2)&255):0xC0;
    o[4*i+1]=b?((i&1?b[0]+b[2]-6:b[0]-2)&511)|(i&1)<<12|(i&2)<<12:0;
    o[4*i+2]=0xF0FE;
  }
}
#define AT(x,y) (ab(p[0]-(x))<2 && ab(p[1]-(y))<2)
static int ship(volatile u16*p){
  struct S*s=st; int k=~H(0x04000130), t=p[2]==1&&!p[3], i, j, e, n, q; u8*b;
  if(!SHIP){ if(s->ph) corners(0); s->ph=s->cap=s->np=s->act2=0; s->sel=s->keep=-1; return 0; }
  /* touches that are really the app's button mappings (A, X, Y, R1/R3, L1, L3) */
  q=t?AT(85,28)?2:AT(230,172)||AT(118,28)||AT(232,31)||AT(128,170)||AT(128,138):0;
  if(t && !q){ if(s->ph==2) p[2]=0; /* let go of our own touch first */ s->ph=0; s->np=0; s->cap=0; s->act2=0; s->ct=0; corners(0); return 0; } /* a finger */
  e=(q>>1)|(k&1)<<1|(k&0xf0); n=e&~s->pe; s->pe=e; s->ct++; s->mode=PASS; s->rdown=0; s->act=0;
  if(n){ s->act2=n; s->wait=10; }
  p[2]=p[3]=0;
  if(s->ph==3){ /* pen down on the chosen box; stays down with A, so sliders can be dragged */
    b=s->box[s->sel]; q=b[3]==24 && b[1]==142; i=++s->bn; /* q: a weapon, pulled into the slot */
    if(q){ if(i>3){ s->cx+=(70-s->cx)>>2; s->cy+=(100-s->cy)>>2; } if(i>14){ s->ph=1; s->ct=0; s->keep=s->sel; return 1; } }
    else {
      if((e&0xf1)>1 && i>8){ s->cx+=2*((e>>4&1)-(e>>5&1)); s->cy+=2*((e>>7&1)-(e>>6&1)); s->keep=s->sel; s->act2=0;
        if(s->cx<1) s->cx=1; if(s->cx>254) s->cx=254; if(s->cy<1) s->cy=1; if(s->cy>190) s->cy=190; }
      if(i>4 && !(e&1)){ s->ph=1; s->ct=0; return 1; }
    }
    p[0]=s->cx; p[1]=s->cy; p[2]=1; return 1;
  }
  if(s->ph==2){ /* the boxes are in */
    s->cap=0; s->ph=1; n=s->np;
    if(!n){ s->sel=-1; corners(0); if(--s->wait<0) s->act2=0; s->ct=s->act2?14:0; return 1; }
    for(i=n-1;i>=0;i--){ b=s->box[i]; if(s->cx>=b[0]&&s->cx<b[0]+b[2]&&s->cy>=b[1]&&s->cy<b[1]+b[3]) break; }
    if(s->keep>=0 && s->keep<n) i=s->keep; /* same box as before a drag */
    s->keep=-1; q=s->act2; s->act2=0; j=i;
    if(i<0){
      for(j=0;j<n-1 && s->box[j][2]==56&&s->box[j][3]==32;) j++; if(s->box[j][2]==56&&s->box[j][3]==32) j=0; }
    else if(q&0xf0){
      int best=9999; b=s->box[i]; int mx=b[0]*2+b[2], my=b[1]*2+b[3];
      for(e=0;e<n;e++){ b=s->box[e]; if(e==i) continue;
        int dx=b[0]*2+b[2]-mx, dy=b[1]*2+b[3]-my, f=q&0x10?dx:q&0x20?-dx:q&0x80?dy:-dy, g=q&0x30?ab(dy):ab(dx);
        if(f<8) continue;
        f+=2*g; if(f<best){ best=f; j=e; } }
    }
    if(q&2){ for(j=0;j<n && !(s->box[j][2]==56&&s->box[j][3]==32);) j++; if(j==n) j=n>1; q|=1; }
    b=s->box[j]; s->sel=j; s->cx=b[0]+(b[2]>>1); s->cy=b[1]+(b[3]>>1);
    if(q&1){ s->ph=3; s->bn=0; corners(0); return 1; }
    s->ct=0;
  }
  if(s->act2 || s->ct>=15 || !s->ph){ s->np=0; s->cap=1; s->ph=2; p[0]=p[1]=255; p[2]=1; if(!s->act2) s->ct=0; }
  corners(s->sel>=0?s->box[s->sel]:0);
  return 1;
}
/* A and B press the buttons drawn on the touch screen; 1 = this step's touch is decided */
static int boxes(volatile u16*p){
  struct S*s=st; int k=~H(0x04000130), a=p[2]==1 && !p[3] && ab(p[0]-85)<4 && ab(p[1]-28)<4;
  int e=a|(k&1)<<1|(k&4)|(k&0x20)>>2|(k&8)<<1, n=e&~s->pe, up=PLAYING&&(BOX||MAP), x=0, y=141, i;
  s->a=a; s->pe=e;
  if(!up && !(e&3)) s->eat=0;
  if(up){
    s->eat=1;
    if(n && !s->bn){
      if(!BOX){ if(QUIT) x=n&1?96:n&2?160:0; else if(n&4){ x=25; y=172; } else if(n&2) s->eat=2; }
      else if(n&3){
        if(!B(0x020DE640)) x=185;               /* more pages */
        else if(W(0x020BFD3C)==5) x=n&1?96:160; /* yes : no */
        else x=128;                             /* OK */
      } else if(n&8) x=71;                      /* page back */
      if(x){ s->qx=x; s->qy=y; s->bn=6; }
    }
  }
  if(!PLAYING && !s->bn){
    if(n&1 && B(0x020E4A04)==11){ s->qx=245; s->qy=183; s->bn=6; }      /* SKIP on the story text */
  }
/* bot lobby (the screen whose last picture is "highlight_arrowright"): A = accept the bots one by one, then start; START = start game */
  { int*t=*(int**)0x020E357C;
    int c=B(0x020E4A04)==2?B(0x020E7902):0; s->lk&=(1<<c)-1;
    if(c && n&17 && !s->bn){
      if((u32)t-0x02000000u<0x3fff00u && !((u32)t&3) && t[0]==0x68676968 && t[4]==0x74686769){
        for(i=0;i<c && s->lk>>i&1;i++);
        if(n&16 || i==c){ s->qx=195; s->qy=41; }
        else { s->lk|=1<<i; s->qx=i==0?212:i==1?155:97; s->qy=i==1?63:139; }
        s->bn=6;
      }
    }
  }
/* match results: A = play again, B = quit (the open screen's description is at 0x0214C7E4; 0x0214C1E4 is set while a question covers it) */
  if(B(0x020E4A04)==2 && n&3 && !s->bn){
    u32 o=W(0x0214C7E4);
    if(o-0x02000000u<0x3fff00u && !(o&3) && H(o+0x16)==0x480 && W(o+0x18)==0x003a0481 && !B(0x0214C1E4)){ s->qx=n&1?200:110; s->qy=178; s->bn=6; s->eat=3; }
    /* online "make this game available to": the game's own button press on the check mark opens a lobby that never works; a touch does */
    if(o-0x02000000u<0x3fff00u && !(o&3) && W(o+0x14)==0x0b1a0033 && W(o+0x18)==0x00440b1b && W(o+0x1c)==0x0b02073b && n&1 && !B(0x0214C1E4)){ s->qx=128; s->qy=136; s->bn=6; s->eat=3; }
  }
  if(s->bn){ s->bn--; p[0]=s->qx; p[1]=s->qy; p[2]=s->bn>2; p[3]=0; }
  else if(a && (s->eat || !PLAYING)) p[2]=0;
  else return 0;
  s->mode=PASS; s->rdown=0; s->act=0; return 1;
}
/* crosshair: red = locked on, amber = locked but something is in the way */
static void reticle(void){
  struct S*s=st; volatile u16*c=(volatile u16*)0x050003E0, *r1=(volatile u16*)0x020DE916, *r2=(volatile u16*)0x020DE89E; int i;
  if(s->tgt){
    for(i=1;i<16;i++) c[i]=s->lost?(i==2?0x0193:0x029F):(i==2?0x0412:0x0C5F);
    i=H(0x05000206); if(!s->lost && (i&31)>22 && (i>>5&31)<12) for(i=2;i<16;i++) c[i]=0x7FFF; /* Trace's own crosshair is red: white instead */
    c[1]=0x0004; if(c[3]!=0x7FFF) c[4]=s->lost?0x23DF:0x2D7F; *r1=*r2=15;
  } else { if(*r1==15) *r1=0; if(*r2==15) *r2=0; }
}
__attribute__((section(".text.hook"),used)) void hook(volatile u16*p){
  ((void(*)(volatile u16*))0x020524f8)(p);
  struct S*s=st; u8*me=LOCAL; int i;
  if(pad->live){ pad->live--; if(pad->x>=0 && p[2]!=1){ p[0]=pad->x; p[1]=pad->y; p[2]=1; p[3]=0; } }
  if(!ship(p) && !boxes(p)) pen(p);
  /* Every console works out double taps (= jump) from the touches it gets: a second touch 3 to 7 steps after the last one.
     Hold the aiming pen back until that has passed, so other players don't see a jump. Never a button: it would get lost. */
  i=p[2]==1 && !p[3];
  if(s->mode==AIM && NET && !BOX && i && !s->was && s->since<9) p[2]=i=0;
  if(i && !s->was) s->since=0; else if(s->since<99) s->since++;
  s->was=i;
  if(H(me)!=25 || !B(0x020E78FC)){ s->tgt=0; s->act=0; reticle(); return; }
  W(me+0xfc)=256<<12; /* step phase of the walk; the game's next +14 makes it 270 degrees, where the bobbing is zero */
  W(me+0x644)=W(me+0x44c)=W(me+0x684)=W(me+0x688)=0; /* no hit shake, landing dip, sideways or forward tilt */
  if(H(me+0x408)>30) H(me+0x408)=30; /* steps without input: from 60 on the game lets the view drift */
  if(!wants(me)) s->tgt=0; /* letting go forgets the target */
  reticle();
  if(!s->act){ s->f[0]=s->f[1]=0; if(wants(me)){ s->act=1; s->tx=s->ty=0; } }
}
