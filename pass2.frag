#version 120
//
// pass2.frag
//

uniform sampler2D diffuse;              // 拡散反射光のテクスチャユニット
uniform sampler2D specular;             // 鏡面反射光のテクスチャユニット
uniform sampler2D ambient;              // 環境光のテクスチャユニット
varying vec2 texcoord;                  // テクスチャ座標

void main(void)
{
  vec4 d = texture2D(diffuse, texcoord);
  vec4 s = texture2D(specular, texcoord);
  vec4 a = texture2D(ambient, texcoord);
  
  gl_FragColor = d + s + a;
}
