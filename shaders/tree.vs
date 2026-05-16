#version 330

layout(location = 0) in vec3 vsiPosition;
layout(location = 1) in vec3 vsiNormal;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec3 vsoNormal;
out vec3 vsoFragPos;

void main(void) {
  vec4 worldPos = modelMatrix * vec4(vsiPosition, 1.0);
  vsoFragPos    = worldPos.xyz;
  vsoNormal     = mat3(transpose(inverse(modelMatrix))) * vsiNormal;
  gl_Position   = projectionMatrix * viewMatrix * worldPos;
}
