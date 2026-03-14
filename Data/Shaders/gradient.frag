uniform float time;
uniform vec2 resolution;

void main() {

    vec2 uv = gl_FragCoord.xy / resolution.xy;

    float wave1 = sin(uv.x * 3.0 + time * 0.5) * 0.5 + 0.5;
    float wave2 = cos(uv.y * 2.0 - time * 0.3) * 0.5 + 0.5;

    vec3 colourA = vec3(0.45, 0.0, 0.76); // Purple
    vec3 colourB = vec3(0.086, 0.541, 0.541); // Teal

    vec3 finalColour = mix(colourA, colourB, (wave1 + wave2) / 2.0);

    gl_FragColor = vec4(finalColour, 1.0);
}