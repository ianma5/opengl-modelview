#version 330 core

// from VS
//in vec3 vertexColor;
in vec3 fragPos;
in vec3 normal;
in vec2 UV;

uniform float near;
uniform float far;

uniform mat4 modelmatrix;
uniform mat4 perspective;

uniform vec3 lightPosition;
uniform vec3 lightColor;

uniform vec3 objColor;

uniform vec3 cameraPosition;

uniform sampler2D uTex;

out vec4 FragColor;


void main()
{
    // to show the z buffer
//     float depth = gl_FragCoord.z;
//     float ndc = depth * 2.0f - 1.0;
//     float linearDepth = (2.0 * near * far ) / (far + near - ndc * (far - near));
//     FragColor = vec4(vec3(linearDepth), 1.0);

    //FragColor = vec4(vertexColor, 1.0);
    // phong shading section //

    // texture mapping
     vec3 texColor = texture(uTex, UV).rgb;

    // ambient lighting
    float ambient = 0.1;
    vec3 ambience = ambient * lightColor;

    // diffuse
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize(lightPosition - fragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor;

    // specular
    float specularStrength = 0.5;

    vec3 viewDir = normalize(cameraPosition - fragPos);
    vec3 reflectDir = normalize(reflect(-lightDir, norm));

    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColor;

    vec3 lighting_result = (ambience + diffuse + specular) * texColor;
    FragColor = vec4(lighting_result, 1.0);
}

//