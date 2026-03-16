#ifdef GL_ES
precision mediump float;
#endif

uniform vec2 resolution;
uniform float time;

// https://thebookofshaders.com/10/
float hash(vec2 p) {
    return fract(sin(dot(p.xy,vec2(12.9898,78.233)))* 43758.5453123);
}

void main() {
    vec2 uv = gl_FragCoord.xy / resolution.xy;
    uv.x *= resolution.x / resolution.y;


    vec2 grid_uv = fract(uv * 40.0) - 0.5;
    vec2 id = floor(uv * 40.0);

    float n = hash(id);

    float twinkle = sin(time * (n * 3.0) + (n * 6.28)) * 0.5 + 0.5;

    float dist = length(grid_uv);
    float star = smoothstep(0.1, 0.05, dist);

    vec3 col = vec3(star * twinkle * n);

    gl_FragColor = vec4(col, 1.0);
}