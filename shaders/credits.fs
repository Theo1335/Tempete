#version 330

in  vec2 vsoTexCoord;
uniform sampler2D tex;
out vec4 fragColor;

void main(void) {
  fragColor = texture(tex, vsoTexCoord);
}
