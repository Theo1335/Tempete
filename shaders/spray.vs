#version 330

layout(location = 0) in vec3 vsiPosition;

uniform mat4  viewMatrix;
uniform mat4  projectionMatrix;
uniform float pointSize;
uniform float time;

void main(void) {
  vec3 pos = vsiPosition;
  float speed = 0.3 + mod(float(gl_VertexID) * 0.17, 0.5);
  pos.y = mod(pos.y + time * speed, 3.0);
  gl_Position  = projectionMatrix * viewMatrix * vec4(pos, 1.0);
  gl_PointSize = pointSize;
}
