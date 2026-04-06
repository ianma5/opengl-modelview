#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;

uniform mat4 modelmatrix;
uniform mat4 perspective;

uniform vec3 lightPosition;
uniform vec3 lightColor;

uniform vec3 objColor;

uniform vec3 cameraPosition;

// sending these to fragment shader

out vec3 vertexColor;
out vec3 normal;
out vec3 fragPos;
out vec2 UV;


void main()
{
    gl_Position = (perspective * modelmatrix) * vec4(aPos, 1.0);

    // texture to FS
    UV = aUV;

    // send these to FS for phong
    fragPos = vec3(modelmatrix * vec4(aPos, 1.0));
    normal = normalize(mat3(modelmatrix) * aNormal);

    // gouraud shading section //
    //
    //     // ambient light
    //     float ambient = 0.1;
    //     vec3 ambience = ambient * lightColor;
    //
    //     // diffuse shading
    //     //vec4 vertexPositionWorld4 = modelmatrix * vec4(aPos, 1.0);
    //     vec3 vertexPositionWorld = vec3(modelmatrix * vec4(aPos, 1.0));
    //
    //     vec3 lightDir = lightPosition - vertexPositionWorld;
    //
    //     lightDir = normalize(lightDir);
    //
    //     vec3 aNormalWorld = normalize(mat3(modelmatrix) * aNormal);
    //
    //     float theta = (max(dot(lightDir, aNormalWorld), 0.0));
    //     vec3 diffuse = theta * lightColor;
    //
    //     // specular
    //     float specularStrength = 0.5;
    //     vec3 reflectDir = normalize(reflect(-lightDir, aNormalWorld));
    //     vec3 viewDir = normalize(cameraPosition - vertexPositionWorld);
    //
    //     float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    //     vec3 specular = spec * specularStrength * lightColor;
    //
    //     // combine them all:
    //     vec3 lighting_result = (ambience + diffuse + specular) * objColor;
    //
    //     vertexColor = lighting_result;
}

