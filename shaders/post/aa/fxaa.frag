#version 330 core

in vec2 vUV;

uniform sampler2D uColor;

layout(std140) uniform PushConstants {
  vec4 uTexel;
  vec4 uOptions;
};

out vec4 FragColor;

vec4 fetchColor(vec2 uv) {
  vec4 color = texture(uColor, clamp(uv, vec2(0.0), vec2(1.0)));
  if (color.a > 0.0001)
    color.rgb /= color.a;
  return color;
}

float luminance(vec3 color) {
  return dot(color, vec3(0.299, 0.587, 0.114));
}

vec4 premultiply(vec4 color) {
  color.rgb = clamp(color.rgb, 0.0, 1.0);
  color.a = clamp(color.a, 0.0, 1.0);
  return vec4(color.rgb * color.a, color.a);
}

void main() {
  vec2 texel = uTexel.xy;
  float quality = clamp(uOptions.x, 0.0, 3.0);

  vec4 center = fetchColor(vUV);
  vec4 nw = fetchColor(vUV + texel * vec2(-1.0, -1.0));
  vec4 ne = fetchColor(vUV + texel * vec2(1.0, -1.0));
  vec4 sw = fetchColor(vUV + texel * vec2(-1.0, 1.0));
  vec4 se = fetchColor(vUV + texel * vec2(1.0, 1.0));

  float lumaM = luminance(center.rgb);
  float lumaNW = luminance(nw.rgb);
  float lumaNE = luminance(ne.rgb);
  float lumaSW = luminance(sw.rgb);
  float lumaSE = luminance(se.rgb);

  float lumaMin =
      min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
  float lumaMax =
      max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));
  float range = lumaMax - lumaMin;
  float threshold = mix(0.125, 0.0312, quality / 3.0);
  if (range < max(threshold, lumaMax * 0.125)) {
    FragColor = premultiply(center);
    return;
  }

  vec2 dir = vec2(-((lumaNW + lumaNE) - (lumaSW + lumaSE)),
                   ((lumaNW + lumaSW) - (lumaNE + lumaSE)));
  float dirReduce = max(
      (lumaNW + lumaNE + lumaSW + lumaSE) * (1.0 / 8.0), 1.0 / 128.0);
  float rcpDirMin = 1.0 / (min(abs(dir.x), abs(dir.y)) + dirReduce);
  float span = mix(4.0, 10.0, quality / 3.0);
  dir = clamp(dir * rcpDirMin, vec2(-span), vec2(span)) * texel;

  vec4 colorA = 0.5 * (fetchColor(vUV + dir * (1.0 / 3.0 - 0.5)) +
                       fetchColor(vUV + dir * (2.0 / 3.0 - 0.5)));
  vec4 colorB = colorA * 0.5 +
                0.25 * (fetchColor(vUV - dir * 0.5) +
                        fetchColor(vUV + dir * 0.5));
  float lumaB = luminance(colorB.rgb);
  vec4 result = (lumaB < lumaMin || lumaB > lumaMax) ? colorA : colorB;
  FragColor = premultiply(result);
}
