R"(
cbuffer Params:register(b0){
 row_major float4x4 vp;
 row_major float4x4 sun;
 float4 eye;
 float4 mode;
 float4 clock;
 float4 cellLights[3];
 float4 workLight;
}
Texture2D<float> depthMap:register(t0);
SamplerComparisonState cmp:register(s0);
struct In{float3 p:POSITION;float3 n:NORMAL;float4 o:DATA0;float4 x:DATA1;float4 y:DATA2;float4 z:DATA3;float4 color:DATA4;};
Texture2D<float4> cityArt:register(t2);
Texture2D<float4> dormArt:register(t3);
Texture2D<float4> labArt:register(t4);
Texture2D<float4> memoryArt:register(t5);
Texture2D<float4> faceArt:register(t6);
SamplerState linearSampler:register(s1);
struct Out{float4 p:SV_POSITION;float3 n:NORMAL;float3 world:TEXCOORD0;float4 col:COLOR;nointerpolation float3 extra:TEXCOORD1;float2 uv:TEXCOORD2;};
Out VS(In a){
 Out b;
 b.uv=float2(.5+a.p.x,.5-a.p.y);
 float3 x=normalize(a.x.xyz),y=normalize(a.y.xyz),z=normalize(a.z.xyz);
 b.n=normalize(x*a.n.x+y*a.n.y+z*a.n.z);
 float3 p=a.o.xyz+a.x.xyz*a.p.x+a.y.xyz*a.p.y+a.z.xyz*a.p.z;
 p+=a.y.w*(b.n-2*(x*a.p.x+y*a.p.y+z*a.p.z));
 b.p=mul(float4(p,1),vp);
 if(mode.x==1 && (a.o.y>11.9 || abs(a.o.y-4.56)<.001 || abs(a.o.x)>7.86)) b.p=float4(0,0,-1,1);
 if(mode.x==1 && mode.z>=8 && (a.o.y>=3 || abs(a.o.x)>=3.98 || abs(a.o.z)>=2.98)) b.p=float4(0,0,-1,1);
 b.world=p;b.extra=float3(a.o.w,a.x.w,a.z.w);b.col=a.color;return b;
}
float hash(float2 p){
 float3 h=frac(p.xyx*float3(.1031,.1030,.0973));
 h+=dot(h,h.yzx+33.33);
 return frac((h.x+h.y)*h.z);
}
float valueNoise(float2 p){
 float2 i=floor(p),f=frac(p);f=f*f*(3-2*f);
 return lerp(lerp(hash(i),hash(i+float2(1,0)),f.x),lerp(hash(i+float2(0,1)),hash(i+1),f.x),f.y);
}
float4 PS(Out b):SV_TARGET{
 float3 n=normalize(b.n),p=b.world;
 float3 toEye=eye.xyz-p,v=normalize(toEye);
 bool room=mode.z==1;
 bool tool=mode.y==3;
 if(tool && b.extra.y==8)return float4(faceArt.SampleLevel(linearSampler,b.uv*float2(.499,1),0).rgb,.16);
 float3 l=normalize(room?float3(.84,.73,-.27):float3(.48,.94,-.48));
 float3 base=b.col.rgb;float a=b.col.a;
 if(mode.y==1)return float4(base*1.24,a);
 if(mode.y==2)return float4(base,a*(.47+.28*sin(b.p.y*1.5)+.6*pow(1-abs(dot(n,v)),2)));
 bool lab=mode.z>=8;
 float3 uv=mul(float4(p+n*(lab?.005:.016),1),sun).xyz;
 uv.xy=uv.xy*float2(.5,-.5)+.5;
 float shade=1;
 if(!tool && all(uv.xy>0)&&all(uv.xy<1)){
 shade=0;
 [unroll]for(int i=-1;i<=1;i++)[unroll]for(int j=-1;j<=1;j++)
 shade+=depthMap.SampleCmpLevelZero(cmp,uv.xy+float2(i,j)*1.36/2048,uv.z-(lab?.00016:.00055))/9;
 }
 float2 st=abs(n.y)>.62?p.xz:abs(n.x)>.6?p.zy:p.xy;
 float dist=length(toEye);
 float detail=1-smoothstep(.002,.012,max(fwidth(st.x),fwidth(st.y)));
 float speckle=(hash(floor(st*184))-.5)*detail;
 float stain=valueNoise(st*1.9)*.46+valueNoise(st*7)*.31+valueNoise(st*21)*.23;
 float rough=tool?.91+.04*speckle:.84+.26*stain+.079*speckle;
 if(b.extra.y==1){
 float grain=3*valueNoise(st*float2(16,1.76))+1.6*valueNoise(st*float2(2,1));
 rough=.88+.06*sin(st.x*174+grain*4)+.1*grain+.065*speckle;
 }
 if(abs(p.x)>7.7&&!tool){
 rough*=.85+.17*valueNoise(float2(st.x*15,st.y*.6))+.08*stain;
 }
 float3 r=reflect(-v,n);
 float ndl=saturate(dot(n,l)),rim=pow(saturate(1-abs(dot(v,n))),4);
 float3 reflection=float3(.66,.74,.74)*smoothstep(.24,.98,r.y)*.17;
 float spec=pow(saturate(dot(n,normalize(v+l))),38)*.31*shade;
 float strip=pow(saturate(1-abs(r.y*.77+r.z*.58-.46)),14);
 float ambient=.39+.12*n.y;
 float3 diff=ambient*float3(.89,1,1.03);
 if(room){
 float bands=smoothstep(.16,.36,sin((p.y+.44*p.x+.18*p.z)*21));
 float beam=smoothstep(-4.8,-2.2,p.x+p.y*1.1+p.z*.16);
 float sunLit=.65+beam*(.30+.18*bands);
 diff+=float3(1,.79,.49)*(.19+ndl*.82*shade*sunLit);
 diff+=float3(.62,.79,.66)*.25*saturate(n.y*.64+.62);
 diff+=float3(.16,.11,.03)*beam*bands*shade;
 }else{
 float pool=1/(1+.021*p.x*p.x+.56*abs(sin(p.z*.628)));
 diff+=float3(.7,.88,.97)*(.13+.24*pool);
 diff+=float3(.98,.94,.82)*(.13+.52*shade)*ndl;
 diff+=float3(.21,.16,.07)*saturate(1-abs(p.x)*.23)*saturate(p.z*.09);
 }
 if(mode.z==2)diff+=float3(.31,.11,.025);
 float metal=tool?.9:base.g>base.r&&base.r>.35?.72:.29;
 if(tool)diff=float3(.39,.44,.44)+.47*saturate(dot(n,normalize(float3(-.57,.75,-.45))))+.21*n.y;
 float3 c=base*diff*rough+spec*.65+metal*(reflection+strip*.17+rim*.14);
 if(abs(n.y)>.96&&p.y<.01)c+=float3(.11,.106,.075)*pow(saturate(r.y),6);
 if(room&&!tool){
 c+=float3(.01,.16,.092)*saturate(1-length(p-float3(-2.55,1.65,3.11))*1.42);
 c+=float3(.34,.22,.076)*saturate(1-length(p-float3(-3.66,1.52,3.74))*1.16);
 }
 c=lerp(c,base*(1+.54*b.extra.x),b.extra.x);
 if(!tool){
 c=lerp(c,mode.z==2?float3(1,.63,.35):float3(.46,.58,.58),saturate((dist-6)*(room?.007:.014)));
 }
 if(lab && !tool){
  // Warm work light, cool overhead strips and their broad reflections.
  float mains=saturate(mode.z-8);
  float3 warm=float3(1,.735,.425),cool=float3(.63,.86,1);
  float3 bulb=workLight.xyz-p;
  bulb.x-=clamp(bulb.x,-.32,.32);
  float pool=1/(1+1.55*dot(bulb,bulb));
  float3 ray=normalize(bulb);
  float bank=exp(-.64*pow(abs(abs(p.x)-1.85),2));
  float diffuse=saturate(dot(n,ray));
  float3 fill=cool*(.26+.065*n.y+.12*ndl*shade);
  fill+=warm*pool*(.85+1.93*diffuse)*(.92+.08*shade)*(1-.63*mains);
  fill+=float3(.48,.81,.77)*mains*smoothstep(3.65,5.3,p.x);
  fill+=mains*float3(.89,.96,1)*(.28+.12*bank+.4*ndl*shade+.08*n.y);
  float3 lit=base*rough*fill;
  float polished=b.extra.y==11?1:.38;
  float shine=pow(saturate(dot(n,normalize(v+ray))),46)*pool;
  float softbox=pow(saturate(1-abs(r.y-.61)),16);
  lit+=polished*(warm*shine*1.32+cool*(rim*.18+softbox*.105+spec*(.15+mains)));
  if(b.extra.y==11)lit*=.93+.12*valueNoise(st*float2(3,350))*detail;
  if(b.extra.y==12){
   float frost=valueNoise(st*18+.68*stain);
   lit=lerp(lit,float3(.56,.86,1),.12+.47*rim+.29*frost);
   lit+=.37*smoothstep(.78,.98,frost)+.25*softbox;
  }
  if(n.y>.95 && p.y<.02){
   float2 spot=p.xz+r.xz*3.07/max(.05,r.y);
   float stripLight=exp(-2.7*abs(abs(spot.x)-1.85))*(1-smoothstep(2,3.5,abs(spot.y)));
   lit+=cool*(.035+rim*.12+stripLight*.34*mains)*(.35+stain);
  }
  // When the mains are off even emissive strips, frost, and floor reflections
  // are dark. Only the recessed bulb reaches the cut leads below it.
  float3 local=(p-workLight.xyz+float3(0,.43,-.20))*float3(1.15,1.04,1.45);
  float cone=1-smoothstep(.38,.96,length(local));
  float3 emergency=base*rough*float3(1,.87,.71)*(.29+.26*diffuse)+warm*shine*.12;
  emergency=lerp(emergency,base*.83,b.extra.x)*cone;
  c=lerp(emergency,lerp(lit,base*1.74,b.extra.x),mains);
  // Two persistent hit lights and one short-lived impact, including missed shots.
  [unroll]for(int j=0;j<3;j++){
   float4 hit=cellLights[j];
   float3 delta=p-hit.xyz;
   float3 hue=hit.w<0?float3(.055,.39,1):float3(1,.255,.026);
   float spill=saturate(1-dot(delta,delta)*(j==2?2.5:1.18));
   c+=hue*abs(hit.w)*spill*spill*(base+.17)*(j==2?1.45:.68);
  }
  if(b.extra.z>0){
   float3 selected=b.extra.z<1.5?float3(.055,.39,1):float3(1,.255,.026);
   c+=selected*(.22+1.28*rim+.12*sin(clock.x*4));
  }
 }
 else if(mode.z>=3 && !tool){
  float tm=clock.x;
  // Overhead light pools, falloff from the inspection lamp and reflected strips on wet floors.
  bool yard=mode.z==4.5;
  bool cavern=mode.z==4 || yard;
  bool theatre=mode.z==6;
  float2 lamp=frac((p.xz+float2(3,3))/6)-.5;
  float beam=exp(-9*dot(lamp,lamp));
  float noise=(hash(floor(st*132))-.5)*detail;
  float leak=valueNoise(float2(st.x*13,st.y*.82));
  float wet=.89+stain*.28+.11*noise-.17*leak;
  float seams=(1-smoothstep(0,.007,abs(frac(st.x*.61)-.5)))*detail;
  float drip=valueNoise(float2(st.x*3.72,st.y*.3));
  if(abs(n.y)<.1 && b.extra.x==0){
   wet*=.97+.38*drip-.35*seams-.23*smoothstep(.67,.91,leak);
   wet*=.79+.21*smoothstep(0,.73,frac(st.y*.28));
  }
  float pool=theatre?exp(-.18*dot(p.xz-float2(4,42),p.xz-float2(4,42))):beam;
  float cone=smoothstep(.78,.998,dot(normalize(clock.yzw),-v));
  float power=(.28+.24*shade+.61*pool)*(.68+.43*saturate(n.y+.26))+
    (.12+.44*cone)*saturate(1-dist*.077);
  if(theatre)power=.14+pool*1.25+.33*cone*saturate(1-dist*.103);
  if(mode.z==5)power*=.8+.08*sin(tm*4)+.07*sin(tm*27);
  float gleam=pow(saturate(1-abs(r.x*.79-r.z*.38)),23)*.16;
  c=base*power*wet*float3(.82,.966,1.04)+float3(.72,.85,.9)*(spec*.47+gleam*.27+rim*.106);
  c+=base*float3(.21,.103,.045)*saturate(-n.y+.31)*(.53+pool);
  if(n.y>.9){
   float2 spot=frac((p.xz+r.xz*3.4/max(.08,r.y))/6+.5)-.5;
   float lines=exp(-85*spot.x*spot.x-9*spot.y*spot.y);
   c+=(.13*beam+(.075+.28*rim)*lines)*wet*float3(.57,.81,.89);
  }
  if(cavern)c=c*.9+float3(.006,.014,.022);
  if(mode.z==3.5 && p.z<20){
    float3 lampDir=float3(-2.73,1.51,3.21)-p;
    float desk=1/(1+2.3*dot(lampDir,lampDir));
    desk*=.24+.76*smoothstep(-.13,.18,lampDir.y);
    float3 yellow=float3(1,.58,.225);
    c+=yellow*desk*(base*(.72+1.55*saturate(dot(n,normalize(lampDir))))+.064);
    float3 windowDir=float3(-4.32,1.85,1.5)-p;
    float slats=.66+.34*smoothstep(-.2,.34,sin((p.y+.39*p.x+.09*p.z)*24));
    float sideLight=slats*saturate(1-abs(windowDir.z)*.36)*saturate(1-abs(windowDir.x)*.24);
    c+=float3(.45,.76,1)*sideLight*(base*(.21+.73*saturate(-n.x+.5*n.y))+.026);
    float3 entry=p-float3(0,2.88,3.68);
    c+=float3(.27,.72,.87)*(base+.08)*.74/(1+dot(entry,entry)*1.42);
  }
  if(yard){
    // Sodium inspection lamps beside the two motors and cold spill from the recorder.
    float3 hoist=p-float3(-9,2.9,18), gate=p-float3(8,2.9,23);
    float3 recorder=p-float3(-1,1.4,10.68);
    float3 lampPost=float3(abs(p.x)-14.8,p.y-3.3,frac(p.z*.25)*4-2);
    float warm=1/(1+.17*min(dot(hoist,hoist),dot(gate,gate)));
    float cold=1/(1+.31*dot(recorder,recorder))+.46/(1+.24*dot(lampPost,lampPost));
    float3 spill=warm*float3(1,.46,.14)+cold*float3(.05,.91,1);
    c+=base*wet*(float3(.085,.116,.15)+spill*.94)+spill*.05;
    if(n.y>.94 && p.y<.01){
      float puddle=smoothstep(.41,.56,valueNoise(p.xz*float2(.69,1.36))*.65+.35*stain);
      float3 refl=cityArt.SampleLevel(linearSampler,float2(.5+.48*r.x,.69-.59*r.y+.024*noise),0).rgb;
      c+=puddle*(.23+.57*rim)*(refl*float3(.75,.95,1.1)+spill*.84);
    }
  }
  // Colored light follows the amount left inside each transfer cylinder.
  [unroll]for(int idx=0;idx<3;idx++){
    float4 cell=cellLights[idx];
    if(cell.w!=0){
      float3 delta=cell.xyz-p;
      float falloff=saturate(1-dot(delta,delta)*.065)/(1+.81*dot(delta,delta));
      float3 color=cell.w<0?float3(.04,.98,.87):float3(1,.475,.12);
      float diffuse=saturate(dot(n,normalize(delta)));
      float sheen=pow(saturate(dot(r,normalize(delta))),16);
      c+=color*abs(cell.w)*falloff*(base*(.53+1.32*diffuse)+.63*sheen+.035);
    }
  }
  if(b.extra.y>=2){
    float2 t=saturate(b.uv);
    float3 f=base;
    if(b.extra.y==2) f=labArt.SampleLevel(linearSampler,float2(.829,.461)+t*float2(.076,.15),0).rgb;
    if(b.extra.y==3){
     float drops=valueNoise(float2(t.x*148,t.y*9-tm*.19));
     f=dormArt.SampleLevel(linearSampler,float2(.025,.359)+t*float2(.16,.188)+.002*drops,0).rgb;
     f+=float3(.32,.51,.68)*(.21*smoothstep(.78,.98,drops)+.14*rim);
    }
    if(b.extra.y==4) f=cityArt.SampleLevel(linearSampler,float2(.044,.007)+t*float2(.93,.89),0).rgb;
    if(b.extra.y==5) f=memoryArt.SampleLevel(linearSampler,float2(.064,.16)+t*float2(.122,.56),0).rgb;
    if(b.extra.y==6) f=labArt.SampleLevel(linearSampler,float2(.705,.165)+t*float2(.28,.566),0).rgb;
    if(b.extra.y==7) f=faceArt.SampleLevel(linearSampler,float2(.5,0)+t*float2(.499,.99),0).rgb*.59;
    if(b.extra.y==8) f=faceArt.SampleLevel(linearSampler,t*float2(.499,1),0).rgb;
    if(b.extra.y==9 || b.extra.y==10){
      f=faceArt.SampleLevel(linearSampler,float2(.578,0)+t*float2(.349,.83),0).rgb*1.38;
      if(b.extra.y==10)f=lerp(f,dot(f,float3(.30,.59,.11)).xxx,.83)*(.86+.2*noise)+.13*(1-smoothstep(.16,.27,t.y));
    }
    c=f*(b.extra.y==4?1.22:b.extra.y==3?1.26:.46+power*.68);
  }
  if(b.extra.x>0)c=lerp(c,base*1.68,b.extra.x);
  float fog=saturate(1-exp(-max(0,dist-3)*(cavern?.011:.034)));
  if(b.extra.y==4)fog=.03;
  c=lerp(c,cavern?float3(.163,.207,.24):float3(.082,.128,.151),fog);
  if(theatre)c+=.096*exp(-.37*abs(p.x-4))*saturate(p.y*.52);
  if(mode.z==7)c*=float3(1.6,.19,.16);
 }
 if(lab && tool){
  float mains=saturate(mode.z-8);
  c*=lerp(.24,1,max(mains,saturate(b.extra.x)));
 }
 return float4(c,tool?dist*.34:1/b.p.w+b.extra.z*128);
}
Texture2D<float4> image:register(t1);
Texture2D<float4> bloom:register(t7);
struct Pixel{float4 p:SV_POSITION;float2 uv:TEXCOORD0;};
Pixel quadVS(uint i:SV_VertexID){
 Pixel p;p.uv=float2((i<<1)&2,i&2);p.p=float4(p.uv*float2(2,-2)+float2(-1,1),0,1);return p;
}
float4 tap(float2 uv){return image.SampleLevel(linearSampler,uv,0);}
float luminance(float3 rgb){return dot(rgb,float3(.299,.587,.114));}
float4 extractLight(Pixel i):SV_TARGET{
 float3 light=0;
 [unroll]for(int y=-1;y<=1;y+=2)[unroll]for(int x=-1;x<=1;x+=2){
  float3 c=tap(i.uv+float2(x*mode.w,y*eye.w)).rgb;
  float peak=max(c.r,max(c.g,c.b));
  light+=c*smoothstep(.84,1.48,peak);
 }
 return float4(light*.25,1);
}
float3 halo(float2 uv,float lod){
 float2 d=float2(mode.w,eye.w)*exp2(lod)*2.1;
 return .25*(bloom.SampleLevel(linearSampler,uv+d,lod).rgb+
             bloom.SampleLevel(linearSampler,uv-d,lod).rgb+
             bloom.SampleLevel(linearSampler,uv+float2(d.x,-d.y),lod).rgb+
             bloom.SampleLevel(linearSampler,uv+float2(-d.x,d.y),lod).rgb);
}
float group(float z){return floor((z+1)/128);}
float4 finish(Pixel i):SV_TARGET{
 float2 pix=float2(mode.w,eye.w),uv=i.uv;
 float4 center=tap(uv);
 float3 c=center.rgb;
 float tag=group(center.a);
 float d=max(.001,center.w-tag*128);
 float2 a=float2(pix.x,0),b=float2(0,pix.y);
 float4 left=tap(uv-a),right=tap(uv+a),top=tap(uv-b),bottom=tap(uv+b);
 float2 grad=float2(luminance(right.rgb-left.rgb),luminance(bottom.rgb-top.rgb));
 float2 dir=float2(grad.y,-grad.x)/max(.03,length(grad));
 float3 edge=(tap(uv+dir*pix*.86).rgb+tap(uv-dir*pix*.86).rgb)*.5;
 float3 avg=.25*(left.rgb+right.rgb+top.rgb+bottom.rgb);
 c=lerp(c,lerp(edge,avg,.22),.72*smoothstep(.045,.32,length(grad)));
 float occ=0;
 float2 disk=float2(.65,.76);
 float radius=clamp(114/d,6,48)*(.001389/eye.w);
 [unroll]for(int j=1;j<=14;j++){
 float f=j/14.;
 float2 offset=disk*(1.8+f*f*radius);
 // Depth and object ID share alpha. Interpolating them creates false
 // occluders at the silhouettes of interactable objects.
 float z=tap(uv+pix*round(offset)).a;
 float diff=d-(z-128*group(z));
 float threshold=.002*d+f*.027;
 occ+=smoothstep(threshold,threshold*4,diff)*saturate(1-diff/(.17+d*.088));
 disk=mul(float2x2(-.737,-.676,.676,-.737),disk);
 }
 c*=1-.9*occ/14;
 c+=.22*halo(uv,.65)+.27*halo(uv,2.1)+.30*halo(uv,3.7);
 // Roll off highlights without clipping the colored fluorescent tubes.
 c=max(0,(c-.25)*1.065+.25);
 float3 excess=max(0,c-.68);
 c=min(c,.68)+excess/(1+excess*2.78);
 c*=1-.43*dot(uv-.5,uv-.5);
 c+=(hash(i.p.xy)-.5)*.006;
 if(tag>0){
 float inner=0,outer=0;
 [unroll]for(int k=0;k<8;k++){
 float2 off=float2(cos(k*.785398),sin(k*.785398));
 inner+=abs(tag-group(tap(uv+pix*round(off*1.85)).a));
 outer+=abs(tag-group(tap(uv+pix*round(off*3.2)).a));
 }
 float3 tint=tag<1.5?(mode.z>=8?float3(.12,.55,1):float3(.17,1,.89)):float3(1,.61,.19);
 float pulse=.5+.5*sin(clock.x*3);
 c=lerp(c,tint,.045+.2*saturate(outer*.34)+(.6+.1*pulse)*saturate(inner*.55));
 }
 return float4(c,1);
}
)"
