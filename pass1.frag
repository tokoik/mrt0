#version 120
//
// pass1.frag
//

varying vec4 ambient;                                                 // ŠÂ‹«Œõ‚Ì”½ŽËŒõ A
varying vec4 diffuse;                                                 // ŠgŽU”½ŽËŒõ D
varying vec4 specular;                                                // ‹¾–Ê”½ŽËŒõ S

void main(void)
{
  gl_FragColor = diffuse + specular + ambient;
  //gl_FragData[0] = diffuse;
  //gl_FragData[1] = specular;
  //gl_FragData[2] = ambient;
}
