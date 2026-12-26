


struct VSInput
{
    float3 Position : POSITION;
};

struct PSInput
{
    float4 Position : SV_POSITION;
};


PSInput mainVS(VSInput Input)
{
    PSInput Output;
    Output.Position = float4(Input.Position, 1.0f);
    return Output;
}

float4 mainPS(PSInput Input) : SV_TARGET
{
    return float4(1.0f, 0.5f, 0.0f, 1.0f);
}