#pragma once

struct EntityAnimation
{
    int positionX = 0;
    int positionY = 0;
    bool reversePlayback = false;

    float timer = 0.0f;

    void update(float deltaTime, float frameDuration, int framesCount)
    {
        if (framesCount <= 0 || frameDuration <= 0.0f)
            return;

        timer -= deltaTime;

        if (timer <= 0.0f)
        {
            timer += frameDuration;
            positionX += reversePlayback ? -1 : 1;
        }

        positionX = (positionX % framesCount + framesCount) % framesCount;
    }

    void setAnimation(int animation, bool reverse = false)
    {
        if (positionY != animation || reversePlayback != reverse)
        {
            positionX = 0;
            positionY = animation;
            reversePlayback = reverse;
            timer = 0.0f;
        }
    }
};
