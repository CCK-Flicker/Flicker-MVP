R"(
cbuffer Params:register(b0){
 row_major float4x4 vp;
 row_major float4x4 sun;
 float4 eye;
 float4 mode;
}
Texture2D<float> depthMap:register(t0);
SamplerComparisonState cmp:register(s0);
struct In{float3 p:POSITION;float3 n:NORMAL;float4 o:DATA0;float4 x:DATA1;float4 y:DATA2;float4 z:DATA3;float4 color:DATA4;};
struct Out{float4 p:SV_POSITION;float3 n:NORMAL;float3 world:TEXCOORD0;float4 col:COLOR;float3 extra:TEXCOORD1;};
Out VS(In a){
 Out b;
 float3 x=normalize(a.x.xyz),y=normalize(a.y.xyz),z=normalize(a.z.xyz);
 b.n=normalize(x*a.n.x+y*a.n.y+z*a.n.z);
 float3 p=a.o.xyz+a.x.xyz*a.p.x+a.y.xyz*a.p.y+a.z.xyz*a.p.z;
 p+=a.y.w*(b.n-2*(x*a.p.x+y*a.p.y+z*a.p.z));
 b.p=mul(float4(p,1),vp);
 if(mode.x==1 && (a.o.y>11.9 || abs(a.o.y-4.56)<.001 || abs(a.o.x)>7.86)) b.p=float4(0,0,-1,1);
 b.world=p;b.extra=float3(a.o.w,a.x.w,a.z.w);b.col=a.color;return b;
}
float hash(float2 p){return frac(52.982*frac(dot(p,float2(.06711,.00583))));}
float valueNoise(float2 p){
 float2 i=floor(p),f=frac(p);f=f*f*(3-2*f);
 return lerp(lerp(hash(i),hash(i+float2(1,0)),f.x),lerp(hash(i+float2(0,1)),hash(i+1),f.x),f.y);
}
float4 PS(Out b):SV_TARGET{
 float3 n=normalize(b.n),p=b.world;
 float3 toEye=eye.xyz-p,v=normalize(toEye);
 bool room=mode.z==1;
 bool tool=mode.y==3;
 float3 l=normalize(room?float3(.84,.73,-.27):float3(.48,.94,-.48));
 float3 base=b.col.rgb;float a=b.col.a;
 if(mode.y==1)return float4(base*1.24,a);
 if(mode.y==2)return float4(base,a*(.47+.28*sin(b.p.y*1.5)+.6*pow(1-abs(dot(n,v)),2)));
 float3 uv=mul(float4(p+n*.016,1),sun).xyz;
 uv.xy=uv.xy*float2(.5,-.5)+.5;
 float shade=1;
 if(!tool && all(uv.xy>0)&&all(uv.xy<1)){
 shade=0;
 [unroll]for(int i=-1;i<=1;i++)[unroll]for(int j=-1;j<=1;j++)
 shade+=depthMap.SampleCmpLevelZero(cmp,uv.xy+float2(i,j)*1.36/2048,uv.z-.00055)/9;
 }
 float2 st=abs(n.y)>.62?p.xz:abs(n.x)>.6?p.zy:p.xy;
 float dist=length(toEye);
 float speckle=hash(floor(st*184))-.5;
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
 return float4(c,tool?dist*.34:1/b.p.w+b.extra.z*128);
}
Texture2D<float4> image:register(t1);
SamplerState linearSampler:register(s1);
struct Pixel{float4 p:SV_POSITION;float2 uv:TEXCOORD0;};
Pixel quadVS(uint i:SV_VertexID){
 Pixel p;p.uv=float2((i<<1)&2,i&2);p.p=float4(p.uv*float2(2,-2)+float2(-1,1),0,1);return p;
}
float4 tap(float2 uv){return image.SampleLevel(linearSampler,uv,0);}
float luminance(float3 rgb){return dot(rgb,float3(.299,.587,.114));}
float4 finish(Pixel i):SV_TARGET{
 float2 pix=float2(mode.w,eye.w),uv=i.uv;
 float4 center=tap(uv);
 float3 c=center.rgb;
 float tag=floor((center.w+1)/128);
 float d=max(.001,center.w-tag*128);
 float2 a=float2(pix.x,0),b=float2(0,pix.y);
 float4 left=tap(uv-a),right=tap(uv+a),top=tap(uv-b),bottom=tap(uv+b);
 float2 grad=float2(luminance(right.rgb-left.rgb),luminance(bottom.rgb-top.rgb));
 float2 dir=float2(grad.y,-grad.x)/max(.03,length(grad));
 float3 edge=(tap(uv+dir*pix*.64).rgb+tap(uv-dir*pix*.64).rgb)*.5;
 c=lerp(c,edge,.52*smoothstep(.07,.36,length(grad)));
 float occ=0;
 float3 glow=0;
 float2 disk=float2(.65,.76);
 float radius=clamp(114/d,6,48);
 [unroll]for(int j=1;j<=14;j++){
 float f=j/14.;
 float2 offset=disk*(1.8+f*f*radius);
 float4 s=tap(uv+pix*offset);
 float diff=d-(s.a-128*floor((s.a+1)/128));
 float threshold=.002*d+f*.027;
 occ+=smoothstep(threshold,threshold*4,diff)*saturate(1-diff/(.17+d*.088));
 float3 bright=tap(uv+pix*disk*(2+f*f*32)).rgb;
 glow+=max(0,bright-.92);
 disk=mul(float2x2(-.737,-.676,.676,-.737),disk);
 }
 c*=1-.97*occ/14;
 c+=glow*.046;
 c=c*(1+.085*c)/(1+.18*max(0,c-.45));
 c=(c-.42)*1.07+.411;
 c*=1-.53*dot(uv-.5,uv-.5);
 c+=(hash(i.p.xy)-.5)*.012;
 if(tag>0){
 float outline=0;
 [unroll]for(int k=0;k<8;k++){
 float2 off=float2(cos(k*.785398),sin(k*.785398))*2.8;
 float adj=floor((tap(uv+pix*off).w+1)/128);
 outline=max(outline,step(.1,abs(tag-adj)));
 }
 c=lerp(c,tag<1.5?float3(.09,.98,.88):float3(1,.57,.12),.09+.91*outline);
 }
 return float4(c,1);
}
)"
