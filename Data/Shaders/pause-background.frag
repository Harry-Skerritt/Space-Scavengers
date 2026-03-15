uniform float time;
uniform vec2 resolution;


void main() {
    vec2 uv = gl_FragCoord.xy / resolution.xy;
    float ratio = resolution.x / resolution.y;
    uv.x *= ratio;


    vec2 p = uv * 3.0;

    for(int i = 1; i < 5; i++) {
        float fi = float(i);
        p.x += 0.4 / fi * sin(fi * p.y + time + 0.3 * fi) + 1.0;
        p.y += 0.4 / fi * sin(fi * p.x + time + 0.5 * fi) + 1.5;
    }

    vec3 colorA = vec3(0.1, 0.0, 0.2);
    vec3 colorB = vec3(0.0, 0.8, 0.7);
    vec3 colorC = vec3(0.5, 0.0, 0.5);

    float brightness = 0.5 * sin(p.x) + 0.5;
    vec3 finalColour = mix(colorA, colorB, brightness);

    finalColour += colorC * (0.3 * cos(p.y) + 0.2);

    gl_FragColor = vec4(finalColour, 1.0);
}