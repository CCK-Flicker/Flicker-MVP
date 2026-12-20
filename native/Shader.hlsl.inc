R"(
cbuffer Params:register(b0){
 row_major float4x4 vp;
 row_major float4x4 sun;
 float4 eye;
 float4 mode;
 float4 clock;
 float4 cellLights[3];
 float4 workLight;
 float4 deskLight;
 float4 vision;
}
Texture2D<float> depthMap:register(t0);
SamplerComparisonState cmp:register(s0);
struct In{float3 p:POSITION;float3 n:NORMAL;float4 o:DATA0;float4 x:DATA1;float4 y:DATA2;float4 z:DATA3;float4 color:DATA4;};
Texture2D<float4> cityArt:register(t2);
Texture2D<float4> dormArt:register(t3);
SamplerState linearSampler:register(s1);
struct Out{float4 p:SV_POSITION;float3 n:NORMAL;float3 world:TEXCOORD0;float4 col:COLOR;nointerpolation float3 extra:TEXCOORD1;float2 uv:TEXCOORD2;float3 local:TEXCOORD3;float bevel:TEXCOORD4;};
Out VS(In a){
 Out b;
 b.uv=float2(.5+a.p.x,.5-a.p.y);
 float3 x=normalize(a.x.xyz),y=normalize(a.y.xyz),z=normalize(a.z.xyz);
 b.n=normalize(x*a.n.x+y*a.n.y+z*a.n.z);
 b.local=a.p;
 b.bevel=a.y.w>0?saturate((1-max(abs(a.n.x),max(abs(a.n.y),abs(a.n.z))))*3.4):0;
 if(a.y.w==0){
  // Inverse transpose, including mirrored and non-uniformly scaled instances.
  float3 nx=cross(a.y.xyz,a.z.xyz),ny=cross(a.z.xyz,a.x.xyz),nz=cross(a.x.xyz,a.y.xyz);
  float3 normal=nx*a.n.x+ny*a.n.y+nz*a.n.z;
  if(dot(normal,normal)>1e-20)b.n=normalize(normal)*sign(dot(nx,a.x.xyz));
 }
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
// Two screen prints from the surface. Local UVs keep the ink aligned on tilted sheets.
float3 travelPrint(float2 t, bool night){
 float3 paper=float3(.98,.86,.63), ink=float3(.055,.14,.17);
 float3 red=float3(.86,.26,.11);
 float2 q=(t-.5)*float2(1,1.4);
 float3 col;
 if(night){
  col=ink+float3(.02,.12,.16)*t.y;
  float2 stars=t*float2(13,18);
  if(hash(floor(stars))>.82 && length(frac(stars)-.5)<.085)col=paper;
  float2 d=q-float2(-.045,-.07);
  float2 u=float2(.84*d.x-.54*d.y,.54*d.x+.84*d.y);
  float band=length(u*float2(1,3.45));
  if(abs(band-.49)<.01)col=paper;
  if(length(d)<.295)col=lerp(red,paper,.36*saturate(.35-d.y*3));
  if(u.y>0 && abs(band-.414)<.036)col=paper;
  if(length(q-float2(.257,-.465))<.064)col=paper;
 }else{
  col=lerp(float3(.18,.51,.55),paper,t.y);
  if(length(q-float2(.16,-.24))<.205)col=red;
  float ridge=.42+.053*sin(t.x*11)+.036*sin(t.x*21)+.021*sin(t.x*39);
  if(t.y>ridge)col=float3(.32,.51,.49);
  float peak=abs(t.x-.32)*.72;
  if(t.y>.32+peak)col=t.y<.44+.027*sin(t.x*58)?paper:float3(.13,.33,.34);
  if(t.y>.64+.072*sin(t.x*5+.4))col=ink;
  if(t.y>.76)col=lerp(float3(.12,.39,.41),paper,.19*sin(t.y*147)+.18);
  float tree=abs(frac(t.x*14)-.5);
  if(t.y<.82 && t.y>.53+.16*hash(floor(t.x*14))+tree*.41)col=ink;
 }
 if(t.y>.87)col=ink;
 if(t.y>.91 && t.y<.936 && t.x<.71 && frac(t.x*15)<.69)col=paper;
 if(length(q-float2(.33,.59))<.035)col=red;
 return any(abs(q)>float2(.463,.663))?paper:col;
}
)"
R"(
// Surface finishes share the object's local coordinates so wear travels with moving parts.
void surfaceFinish(Out b, float2 st, float stain, float speckle, float detail,
                   inout float3 base, inout float gloss, inout float reflectance){
 float id=b.extra.y;
 float3 p=b.local;
 float2 q=abs(b.n.y)>.68?p.xz:abs(b.n.x)>.68?p.zy:p.xy;
 float mottling=valueNoise(st*36)*.63+valueNoise(st*104)*.37;
 float pits=smoothstep(.7,.88,mottling)*detail;
 float patina=valueNoise(st*9+stain*1.6);
 float wear=b.bevel*smoothstep(.27,.78,mottling);
 if(id==1){
  float2 wood=st.yx;
  float warp=valueNoise(wood*float2(8,1.75))*3+valueNoise(wood*float2(26,5))*1.1;
  float grain=sin(wood.x*298+warp*4);
  base*=.72+.23*valueNoise(float2(wood.x*113+warp,wood.y*3))+.057*grain*detail+.13*patina;
  base=lerp(base,float3(.67,.435,.235),wear*.48);
  gloss=34;reflectance=.17;
 }else if(id==11 || id==23 || id==26){
  float brush=lerp(.5,valueNoise(st*float2(5,275)),1-smoothstep(.001,.004,fwidth(st.y)));
  float scratch=smoothstep(.84,.96,valueNoise(st*float2(7,180)+patina*1.3))*detail;
  float3 exposed=id==26?float3(.92,.68,.33):float3(.62,.61,.535);
  base=lerp(base,exposed,saturate(wear*.81+scratch*.54));
  base*=.73+.28*patina+.19*brush-.21*pits;
  gloss=lerp(26,118,brush); reflectance=id==23?.32:.59;
 }else if(id==17 || id==25 || id==27){
  float rings=sin(p.y*170+patina*1.8);
  base*=.63+.44*mottling+.29*patina+.19*speckle-.35*pits;
  if(id==17){
   base*=.95+.045*rings*detail;
   base=lerp(base,float3(.72,.63,.47),.46*smoothstep(.62,.88,patina+.18*mottling));
  }
  if(id==27)base*=1.12-.34*smoothstep(.4,.49,p.y);
  gloss=9;reflectance=.043;
 }else if(id==18 || id==19){
  base*=.93+.14*mottling+.038*speckle;
  if(id==19)base=lerp(base,float3(.45,.39,.09),smoothstep(.33,.49,p.y)*.42);
  gloss=id==18?134:83;reflectance=id==18?.54:.37;
 }else if(id==20){
  float mid=abs(p.z-.054*sin(5*(p.x+.5)));
  float rib=1-smoothstep(.005,.027,mid);
  float vein=1-smoothstep(.012,.078,abs(frac(7*p.x-mid*2.8)-.5));
  base*=.72+.31*patina+.21*mottling+.31*rib+.14*vein*detail;
  gloss=28;reflectance=.088;
 }else if(id==13 || id==16 || id==21 || id==22 || id==24 || id==28){
  float weave=sin(480*st.x)*sin(523*st.y);
  base*=.83+.22*patina+.085*mottling+.14*speckle+.05*weave*detail;
  if(id==22)base+=float3(.22,.134,.058)*(wear+.28*pits);
  if(id==24){
   base*=1-.14*smoothstep(.38,.5,max(abs(q.x),abs(q.y)));
   // Ink density and word breaks on the small maintenance sheets.
   float lineY=(.17-q.y)*14;
   float row=floor(lineY);
   float x=q.x+.39;
   float stroke=hash(float2(floor(x*92),row));
   float word=hash(float2(floor(x*14),row));
   if(row>=0 && row<7 && x>0 && x<.76-.21*hash(row.xx) && word>.1)
    base*=1-(.32+.44*stroke)*(1-smoothstep(.07,.34,abs(frac(lineY)-.5)));
  }
  gloss=id==22?26:10;reflectance=id==22?.17:.037;
 }
}
)"
R"(
float4 PS(Out b):SV_TARGET{
 float3 n=normalize(b.n),p=b.world;
 float3 toEye=eye.xyz-p,v=normalize(toEye);
 bool room=mode.z==1;
 bool tool=mode.y==3;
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
 // The title console tracks the camera. Keep paint wear in its own frame.
 bool express=mode.z==4.25;
 bool terminal=express && toEye.z> -2.55;
 if(terminal){p-=eye.xyz;shade=1;}
 float2 st=abs(n.y)>.62?p.xz:abs(n.x)>.6?p.zy:p.xy;
 float dist=length(toEye);
 float detail=1-smoothstep(.002,.012,max(fwidth(st.x),fwidth(st.y)));
 float speckle=(hash(floor(st*184))-.5)*detail;
 float stain=valueNoise(st*1.9)*.46+valueNoise(st*7)*.31+valueNoise(st*21)*.23;
 // Continuous texture coordinates for curved surfaces, without a projection seam.
 if(b.extra.y==17 || b.extra.y==18 || b.extra.y==19 || b.extra.y==20 || b.extra.y==27){
  float3 local=b.local;
  st=float2(local.x+.43*local.z,local.y-.61*local.z)*.47;
  speckle=(hash(floor(st*311))-.5)*detail;
  stain=.52*valueNoise(st*8)+.32*valueNoise(st*23)+.16*valueNoise(st*54);
 }
 if(b.extra.y==14 || b.extra.y==15){
  base=travelPrint(b.uv,b.extra.y==15)*(.87+.21*stain+.13*speckle);
 }
 if(b.extra.y==13){
  float2 check=abs(frac(st*4.6+.025*stain)-.5);
  float2 stripes=1-smoothstep(.14,.18,check);
  base*=1-.22*(stripes.x+stripes.y);
  base+=float3(.27,.21,.13)*detail*(1-smoothstep(.01,.034,min(abs(check.x-.32),abs(check.y-.32))));
 }
 if(b.extra.y==16){
  float2 q=abs(b.uv-.5);
  float edge=min(.5-q.x,2*(.5-q.y));
  float diamond=dot(abs(frac(b.uv*float2(5,10))-.5),float2(1,1));
  if(edge<.09)diamond=abs(edge-.052)*16;
  base=lerp(base,float3(.77,.53,.29),1-smoothstep(.05,.089,abs(diamond-.32)));
  base*=.91+.18*speckle;
 }
 float rough=tool?.91+.04*speckle:.84+.26*stain+.079*speckle;
 if(abs(p.x)>7.7&&!tool){
 rough*=.85+.17*valueNoise(float2(st.x*15,st.y*.6))+.08*stain;
 }
 float gloss=42, reflectance=.115;
 if(b.extra.y==1 || b.extra.y==11 || b.extra.y==13 || b.extra.y>=16)
  surfaceFinish(b,st,stain,speckle,detail,base,gloss,reflectance);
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
  float3 fill=cool*(.215+.069*n.y+.095*ndl*shade);
  fill+=warm*pool*(.61+2.26*diffuse)*(.74+.26*shade)*(1-.49*mains);
  fill+=float3(.48,.81,.77)*mains*smoothstep(3.65,5.3,p.x);
  fill+=mains*float3(.96,.95,.91)*(.203+.085*bank+.48*ndl*shade+.074*n.y);
  float3 lampRay=deskLight.xyz-p;
  float deskPool=mains*(.15+.85*smoothstep(-.06,.22,lampRay.y))
                 /(1+4.5*dot(lampRay,lampRay));
  fill+=warm*deskPool*(.41+1.12*saturate(dot(n,normalize(lampRay))));
  float3 lit=base*rough*fill;
  float shine=pow(saturate(dot(n,normalize(v+ray))),gloss)*pool;
  float lampShine=pow(saturate(dot(n,normalize(v+normalize(lampRay)))),gloss)*deskPool;
  float softbox=pow(saturate(1-abs(r.y-.61)),16);
  float3 reflected=warm*(shine+lampShine)*1.93+cool*(rim*.27+softbox*.122+spec*(.18+mains));
  float3 tint=b.extra.y==26?float3(1,.71,.34):float3(1,1,1);
  lit+=tint*reflectance*reflected;
  if(b.extra.y==12){
   float frost=valueNoise(st*18+.68*stain);
   float veins=abs(valueNoise(st*8+frost*.46)-.5);
   lit+=float3(.34,.65,.72)*(1-smoothstep(.002,.023,veins))*detail;
   lit*=.84+.27*stain+.092*speckle;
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
  float cone=(1-smoothstep(.38,.96,length(local)))*smoothstep(-.6,-.43,local.y);
  float3 emergency=base*rough*float3(1,.87,.71)*(.29+.26*diffuse)+warm*shine*.12;
  emergency=lerp(emergency,base*.83,b.extra.x)*cone;
  c=lerp(emergency,lerp(lit,base*1.74,b.extra.x),mains);
 }
 else if(mode.z>=3 && !tool){
  float tm=clock.x;
  // Overhead light pools, falloff from the inspection lamp and reflected strips on wet floors.
  bool yard=mode.z==4.5;
  bool cavern=mode.z==4 || yard || express;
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
  bool fabric=b.extra.y==13 || b.extra.y==21;
  c=base*power*wet*float3(.82,.966,1.04)+float3(.72,.85,.9)*(spec*.47+gleam*.27+rim*.106)*(fabric?.11:1);
  c+=base*float3(.21,.103,.045)*saturate(-n.y+.31)*(.53+pool);
  if(n.y>.9 && !fabric){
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
  if(b.extra.y==3 || b.extra.y==4){
    float2 t=saturate(b.uv);
    float3 f=base;
    if(b.extra.y==3){
     float drops=valueNoise(float2(t.x*148,t.y*9-tm*.19));
     f=dormArt.SampleLevel(linearSampler,float2(.025,.359)+t*float2(.16,.188)+.002*drops,0).rgb;
     f+=float3(.32,.51,.68)*(.21*smoothstep(.78,.98,drops)+.14*rim);
    }
    if(b.extra.y==4) f=cityArt.SampleLevel(linearSampler,float2(.044,.007)+t*float2(.93,.89),0).rgb;
    c=f*(b.extra.y==4?1.22:1.26);
  }
  if(b.extra.y>=17 || b.extra.y==1 || b.extra.y==13){
   c*=rough;
   c+=reflectance*(spec+.22*strip+.16*rim);
  }
  if(b.extra.x>0)c=lerp(c,base*1.68,b.extra.x);
  float fog=saturate(1-exp(-max(0,dist-3)*(cavern?.011:.034)));
  if(b.extra.y==4)fog=.03;
  c=lerp(c,cavern?float3(.163,.207,.24):float3(.082,.128,.151),fog);
  if(express && !terminal){
    // Cold spill from the rotating core and amber reflected along the track.
    float2 radial=p.xz-float2(13.5,34);
    float level=frac((p.y-6)/11+.5)-.5;
    float spill=exp(-.15*abs(length(radial)-6)-8*level*level);
    c+=float3(.04,.84,1)*spill*(.14+.12*max(n.y,0)+.08*sin(tm*1.4));
    float2 rail=p.xz-float2(.3,11.8);
    float along=dot(rail,float2(.778,.628)),side=dot(rail,float2(.628,-.778));
    float2 lamps=float2(abs(side)-1.22,p.y+1.84);
    float beamLight=exp(-dot(lamps,lamps)*1.72)*exp(-.73*abs(along+.3));
    float windows=exp(-1.37*abs(p.y+.82)-2*abs(side-1.9))*step(0,along)*step(along,33.8);
    c+=float3(1,.55,.14)*(beamLight*.65+windows*.25);
    c+=float3(.12,.48,.57)*saturate(n.y)*exp(-.13*abs(p.y-.56))*.43;
  }
  if(theatre)c+=.096*exp(-.37*abs(p.x-4))*saturate(p.y*.52);
  if(mode.z==7)c*=float3(1.6,.19,.16);
 }
 // The office campaign uses palette -1 for the bridge and 8..9 for the dark room.
 if((lab || mode.z==-1) && !tool){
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
 if(lab && tool){
  float mains=saturate(mode.z-8);
  c*=lerp(.24,1,max(mains,saturate(b.extra.x)));
 }
 return float4(c,tool?dist*.34:1/b.p.w+b.extra.z*128);
}
)"
R"(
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
 // Keep the sight line sharp. Only the periphery drifts out of focus.
 if(vision.y>0){
  float2 v=uv-.5;
  float pulse=.65+.35*sin(clock.x*2.2);
  float haze=vision.y*smoothstep(.012,.245,dot(v,v));
  float2 drift=float2(.0032*sin(clock.x*1.4),.0024*cos(clock.x*1.8));
  float3 trail=tap(uv+drift+v*.007).rgb;
  c=lerp(c,trail,.23*haze*pulse)*(1-.20*haze*pulse);
 }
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
 float3 tint=tag<1.5?((mode.z>=8||mode.z==-1)?float3(.12,.55,1):float3(.17,1,.89)):float3(1,.61,.19);
 float pulse=.5+.5*sin(clock.x*3);
 float strength=mode.z>=8?.51:1;
 c=lerp(c,tint,strength*(.015+.15*saturate(outer*.34)+(.6+.1*pulse)*saturate(inner*.55)));
 }
 // Soft asymmetric lids fold away completely by the end of the rise.
 if(vision.x<1){
  float2 v=uv-.5;
  float aperture=.68*vision.x-.035;
  float curve=v.x*v.x;
  float lid=max(v.y+.34*curve,-v.y+.46*curve);
  float feather=.023+.044*vision.x;
  c*=1-smoothstep(aperture-feather,aperture+feather,lid);
 }
 return float4(c,1);
}
)"
