#version 330

in vec3 vsoNormal;
in vec3 vsoFragPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 camPos;
uniform vec3 fogColor;

out vec4 fragColor;

void main(void) {
  vec3 norm = normalize(vsoNormal);
  vec3 lightDir = normalize(lightPos - vsoFragPos);
  vec3 viewDir  = normalize(camPos - vsoFragPos);
  vec3 halfDir  = normalize(lightDir + viewDir);

  vec3 waterColor = vec3(0.05, 0.3, 0.6);

  /* Phong */
  vec3 ambient  = 0.10 * lightColor;
  vec3 diffuse  = max(dot(norm, lightDir), 0.0) * lightColor;
  float spec    = pow(max(dot(norm, halfDir), 0.0), 256.0);
  vec3 specular = spec * lightColor;

  vec3 lit = (ambient + diffuse) * waterColor + specular;

  /* brouillard */
  float fogFact = clamp((gl_FragCoord.z - 0.9) / 0.1, 0.0, 1.0);
  lit = mix(lit, fogColor, fogFact);

  fragColor = vec4(lit, 1.0);
}
