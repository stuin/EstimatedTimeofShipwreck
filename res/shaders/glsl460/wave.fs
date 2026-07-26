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

uniform vec2 freq = {20, 20};
uniform vec2 amp = {5, 5};
uniform vec2 speed = {2.5, -2.5};

uniform vec2 pan = {0.05, -0.05};
uniform vec2 offset;

void main()
{
    float pixelWidth = 1.0/size.x;
    float pixelHeight = 1.0/size.y;
    float aspect = pixelHeight/pixelWidth;
    float boxLeft = 0.0;
    float boxTop = 0.0;

    vec2 p = fragTexCoord;
    p.x += cos((fragTexCoord.y - boxTop)*freq.x/(pixelWidth*750.0) + (seconds*speed.x))*amp.x*pixelWidth + seconds*pan.x + offset.x;
    p.y += sin((fragTexCoord.x - boxLeft)*freq.y*aspect/(pixelHeight*750.0) + (seconds*speed.y))*amp.y*pixelHeight + seconds*pan.y + offset.y;

    finalColor = texture(texture0, p)*colDiffuse*fragColor;
}
