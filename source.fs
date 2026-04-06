#version 330 core

// from VS
in vec3 vertexColor;
in vec3 objColor;
in vec3 lightColor;
in vec3 normal;

uniform float near;
uniform float far;

uniform vec3 lightPos;


out vec4 FragColor;


void main()
{
    // to show the z buffer
    // float depth = gl_FragCoord.z;
    // float ndc = depth * 2.0f - 1.0;
    // float linearDepth = (2.0 * near * far ) / (far + near - ndc * (far - near));
    //FragColor = vec4(vec3(linearDepth), 1.0);

    FragColor = vec4(vertexColor, 1.0);
    // phong shading section //

    // ambient lighting
    float ambient = 0.1;
    vec3 ambience = ambient * lightColor;

    vec3 lighting_result = ambience * objColor;
}
