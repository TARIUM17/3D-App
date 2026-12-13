#version 330 core

// output vector (final)
out vec4 fragment;

// inputs from vertex shader
    // object's coords (in world coords)
in vec3 currentPos;
    // normals vector (normal/height map)
    // at this moment I don't devided 'em
in vec3 normal;
    // basic color
in vec3 color;
    // coords of object's texture
in vec2 texCoords;

// uniforms list
uniform sampler2D diffuse0;
uniform sampler2D specular0;

uniform vec3 lightPos;
uniform vec4 lightColor;
uniform vec3 camPos;

// for inten calculation
uniform float attenA;
uniform float attenB;

uniform float dirAngle;

uniform float innerCone;
uniform float outerCone;

// type uniform
uniform int lightType;


vec4 pointLight()
{   
    vec3 lightVector = lightPos - currentPos;
    float dist = length(lightVector);
    float inten = 1.0f / (attenA * dist * dist + attenB * dist + 1.0f);  // equation of the light in computer graphics

    // constants
    float ambient = 0.20f;
    float specularLight = 0.50f;

    // diffuse part
    vec3 norm = normalize(normal);
    vec3 lightDirection = normalize(lightVector);

    float diffuse = max(dot(norm, lightDirection), 0.0f);

    // specular part
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, norm);

    float specularAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0f), 16);
    float specular = specularLight * specularAmount;

    // final output
    return (texture(diffuse0, texCoords) * (diffuse * inten + ambient) + texture(specular0, texCoords).r * specular * inten) * lightColor;
}

vec4 directionLight()
{   
    // constants
    float ambient = 0.20f;
    float specularLight = 0.50f;

    // diffuse part
    vec3 norm = normalize(normal);
    vec3 lightDirection = normalize(vec3(cos(dirAngle), sin(dirAngle), 0.0f));

    float diffuse = max(dot(norm, lightDirection), 0.0f);

    // specular part
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, norm);

    float specularAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0f), 16);
    float specular = specularLight * specularAmount;

    // final output
    return (texture(diffuse0, texCoords) * (diffuse + ambient) + texture(specular0, texCoords).r * specular) * lightColor;
}

vec4 spotLight()
{   
    // constants
    float ambient = 0.20f;
    float specularLight = 0.50f;

    // diffuse part
    vec3 norm = normalize(normal);
    vec3 lightDirection = normalize(lightPos - currentPos);

    float diffuse = max(dot(norm, lightDirection), 0.0f);

    // specular part
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, norm);

    float specularAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0f), 16);
    float specular = specularLight * specularAmount;

    // calculate the intensity of the currentPos based on it's angle to the center of the light cone
    float angle = dot(vec3(0.0f, -1.0f, 0.0f), -lightDirection);
    float inten = clamp((angle - outerCone) / (innerCone - outerCone), 0.0f, 1.0f);

    // final output
    return (texture(diffuse0, texCoords) * (diffuse * inten + ambient) + texture(specular0, texCoords).r * specular * inten) * lightColor;
}

void main()
{
    // final output
    if (lightType == 0) {
        fragment = pointLight();
    }
    else if (lightType == 1) {
        fragment = directionLight();
    }
    else {
        fragment = spotLight();
    }
}