#version 330

layout(location = 0) in vec3 vsiPosition;

uniform mat4  modelMatrix;
uniform mat4  viewMatrix;
uniform mat4  projectionMatrix;
uniform float time;
uniform float amplitude;
uniform float waveSpeed;
uniform sampler2D permTexture;

out vec3 vsoNormal;
out vec3 vsoFragPos;

/* ---- Bruit de Perlin (tp perlin_GPU) ---- */
#define ONE     0.00390625
#define ONEHALF 0.001953125

void simplex(const in vec3 P, out vec3 offset1, out vec3 offset2) {
  vec3 offset0;
  vec2 isX = step(P.yz, P.xx);
  offset0.x  = dot(isX, vec2(1.0));
  offset0.yz = 1.0 - isX;
  float isY = step(P.z, P.y);
  offset0.y += isY;
  offset0.z += 1.0 - isY;
  offset2 = clamp(   offset0, 0.0, 1.0);
  offset1 = clamp( --offset0, 0.0, 1.0);
}

float snoise(vec3 P) {
#define F3 0.333333333333
#define G3 0.166666666667
  float s  = (P.x + P.y + P.z) * F3;
  vec3  Pi = floor(P + s);
  float t  = (Pi.x + Pi.y + Pi.z) * G3;
  vec3  P0 = Pi - t;
  Pi = Pi * ONE + ONEHALF;
  vec3 Pf0 = P - P0;
  vec3 o1, o2;
  simplex(Pf0, o1, o2);

  float perm0 = texture(permTexture, Pi.xy).a;
  vec3  grad0 = texture(permTexture, vec2(perm0, Pi.z)).rgb * 4.0 - 1.0;
  float t0 = 0.6 - dot(Pf0, Pf0);
  float n0 = t0 < 0.0 ? 0.0 : (t0*t0)*(t0*t0)*dot(grad0, Pf0);

  vec3  Pf1 = Pf0 - o1 + G3;
  float perm1 = texture(permTexture, Pi.xy + o1.xy*ONE).a;
  vec3  grad1 = texture(permTexture, vec2(perm1, Pi.z + o1.z*ONE)).rgb * 4.0 - 1.0;
  float t1 = 0.6 - dot(Pf1, Pf1);
  float n1 = t1 < 0.0 ? 0.0 : (t1*t1)*(t1*t1)*dot(grad1, Pf1);

  vec3  Pf2 = Pf0 - o2 + 2.0*G3;
  float perm2 = texture(permTexture, Pi.xy + o2.xy*ONE).a;
  vec3  grad2 = texture(permTexture, vec2(perm2, Pi.z + o2.z*ONE)).rgb * 4.0 - 1.0;
  float t2 = 0.6 - dot(Pf2, Pf2);
  float n2 = t2 < 0.0 ? 0.0 : (t2*t2)*(t2*t2)*dot(grad2, Pf2);

  vec3  Pf3 = Pf0 - vec3(1.0 - 3.0*G3);
  float perm3 = texture(permTexture, Pi.xy + vec2(ONE, ONE)).a;
  vec3  grad3 = texture(permTexture, vec2(perm3, Pi.z + ONE)).rgb * 4.0 - 1.0;
  float t3 = 0.6 - dot(Pf3, Pf3);
  float n3 = t3 < 0.0 ? 0.0 : (t3*t3)*(t3*t3)*dot(grad3, Pf3);

  return 32.0 * (n0 + n1 + n2 + n3);
}

/* ---- Hauteur de vague via Perlin ---- */
float waveY(float x, float z) {
  return amplitude * snoise(vec3(x * 0.4, z * 0.4, time * waveSpeed * 0.25));
}

void main(void) {
  vec3 pos = vsiPosition;
  /* coordonnées monde en XZ (la grille est en [-1,1], on la ramène à [-9.6,9.6]) */
  float wx = pos.x * 9.6;
  float wz = pos.z * 9.6;
  pos.y = waveY(wx, wz);

  float eps = 0.1;
  vec3 va = vec3(eps, waveY(wx + eps, wz) - pos.y, 0.0);
  vec3 vb = vec3(0.0, waveY(wx, wz + eps) - pos.y, eps);
  vec3 normal = normalize(cross(vb, va));

  vec4 worldPos = modelMatrix * vec4(pos, 1.0);
  vsoFragPos = worldPos.xyz;
  vsoNormal  = normal;

  gl_Position = projectionMatrix * viewMatrix * worldPos;
}
