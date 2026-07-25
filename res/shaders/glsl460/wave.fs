#version 460

// Input vertex attributes (from vertex shader)
in vec2 fragTexCoord;
in vec4 fragColor;

// Input uniform values
uniform sampler2D texture0;
uniform vec4 colDiffuse;

// Output fragment color
out vec4 finalColor;

uniform float seconds;

uniform vec2 size;

uniform float freqX = 20;
uniform float freqY = 20;
uniform float ampX = 5;
uniform float ampY = 5;
uniform float speedX = 2.5;
uniform float speedY = -2.5;

uniform float panX = 0.05;
uniform float panY = -0.05;
uniform vec2 offset;

void main()
{
    float pixelWidth = 1.0/size.x;
    float pixelHeight = 1.0/size.y;
    float aspect = pixelHeight/pixelWidth;
    float boxLeft = 0.0;
    float boxTop = 0.0;

    vec2 p = fragTexCoord;
    p.x += cos((fragTexCoord.y - boxTop)*freqX/(pixelWidth*750.0) + (seconds*speedX))*ampX*pixelWidth + seconds*panX + offset.x;
    p.y += sin((fragTexCoord.x - boxLeft)*freqY*aspect/(pixelHeight*750.0) + (seconds*speedY))*ampY*pixelHeight + seconds*panY + offset.y;

    finalColor = texture(texture0, p)*colDiffuse*fragColor;
}
