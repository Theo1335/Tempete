#version 330

in vec3 vsoNormal;
in vec3 vsoFragPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 camPos;

out vec4 fragColor;

uniform vec3 objColor;

void main(void) {
  vec3 brown    = objColor;
  vec3 norm     = normalize(vsoNormal);
  vec3 lightDir = normalize(lightPos - vsoFragPos);
  vec3 viewDir  = normalize(camPos   - vsoFragPos);
  vec3 halfDir  = normalize(lightDir + viewDir);

  vec3 ambient  = 0.15 * lightColor;
  vec3 diffuse  = max(dot(norm, lightDir), 0.0) * lightColor;
  float spec    = pow(max(dot(norm, halfDir), 0.0), 16.0);
  vec3 specular = 0.05 * spec * lightColor;

  fragColor = vec4((ambient + diffuse + specular) * brown, 1.0);
}
