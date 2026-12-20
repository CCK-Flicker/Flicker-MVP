uniform vec3 tint;
uniform float clock;
varying vec3 eye;
varying vec3 normalV;
void main(){
 float rim=pow(1.0-abs(dot(normalize(eye),normalize(normalV))),2.0);
 float scan=0.5+0.5*sin(gl_FragCoord.y*1.3+clock*3.0);
 gl_FragColor=vec4(tint,.06+rim*.34+.08*scan);
 #include <colorspace_fragment>
}
