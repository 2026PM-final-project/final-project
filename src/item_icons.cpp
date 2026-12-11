#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <wincodec.h>
#include "item_icons.hpp"
#include "item_icon_resources.h"
#include <algorithm>
#include <cmath>
#include <memory>

namespace bomber {
namespace {
struct ReleaseCom {
    template<class T> void operator()(T* object)const {if(object)object->Release();}
};
template<class T> using ComPtr=std::unique_ptr<T,ReleaseCom>;

bool decodeIcon(IWICImagingFactory* factory,int id,IconPixels& pixels) {
    HMODULE module=GetModuleHandleW(nullptr);
    HRSRC resource=FindResourceW(module,MAKEINTRESOURCEW(id),MAKEINTRESOURCEW(10));
    if(!resource)return false;
    HGLOBAL loaded=LoadResource(module,resource);
    auto* bytes=static_cast<BYTE*>(loaded?LockResource(loaded):nullptr);
    const DWORD length=SizeofResource(module,resource);
    if(!bytes||!length)return false;
    IWICStream* streamRaw=nullptr;
    if(FAILED(factory->CreateStream(&streamRaw)))return false;
    ComPtr<IWICStream> stream(streamRaw);
    if(FAILED(stream->InitializeFromMemory(bytes,length)))return false;
    IWICBitmapDecoder* decoderRaw=nullptr;
    if(FAILED(factory->CreateDecoderFromStream(stream.get(),nullptr,WICDecodeMetadataCacheOnLoad,&decoderRaw)))return false;
    ComPtr<IWICBitmapDecoder> decoder(decoderRaw);
    IWICBitmapFrameDecode* frameRaw=nullptr;
    if(FAILED(decoder->GetFrame(0,&frameRaw)))return false;
    ComPtr<IWICBitmapFrameDecode> frame(frameRaw);
    UINT width=0,height=0;
    if(FAILED(frame->GetSize(&width,&height))||width!=ItemIconSize||height!=ItemIconSize)return false;
    IWICFormatConverter* converterRaw=nullptr;
    if(FAILED(factory->CreateFormatConverter(&converterRaw)))return false;
    ComPtr<IWICFormatConverter> converter(converterRaw);
    if(FAILED(converter->Initialize(frame.get(),GUID_WICPixelFormat32bppRGBA,
        WICBitmapDitherTypeNone,nullptr,0,WICBitmapPaletteTypeCustom)))return false;
    pixels.resize(ItemIconSize*ItemIconSize*4);
    return SUCCEEDED(converter->CopyPixels(nullptr,ItemIconSize*4,UINT(pixels.size()),pixels.data()));
}
}

// [01] Decode the supplied, color-matched PNG artwork from the executable resources.
bool loadItemIconImages(ItemIconImages& images) {
    const HRESULT initialized=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    if(FAILED(initialized)&&initialized!=RPC_E_CHANGED_MODE)return false;
    struct Apartment {bool owned;~Apartment(){if(owned)CoUninitialize();}} apartment{SUCCEEDED(initialized)};
    IWICImagingFactory* factoryRaw=nullptr;
    if(FAILED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
        IID_IWICImagingFactory,reinterpret_cast<void**>(&factoryRaw))))return false;
    ComPtr<IWICImagingFactory> factory(factoryRaw);
    const int ids[]={IDR_ITEM_FIRE,IDR_ITEM_BOMB,IDR_ITEM_SPEED};
    for(int i=0;i<3;++i)if(!decodeIcon(factory.get(),ids[i],images[i]))return false;
    return true;
}

// [02] Rounded-card normals, upper-left lighting, specular reflection and a soft cast shadow.
IconPixels shadeItemIcon(const IconPixels& source) {
    if(source.size()!=ItemIconSize*ItemIconSize*4)return {};
    IconPixels result(source.size(),0);
    auto height=[](float x,float y) {
        return .35f*std::sqrt(std::max(0.f,1-std::pow(std::abs(x),8.f)-std::pow(std::abs(y),8.f)));
    };
    for(int y=0;y<ItemIconSize;++y)for(int x=0;x<ItemIconSize;++x) {
        const int at=(y*ItemIconSize+x)*4;
        const float nx=(x+.5f-32)/30,ny=(y+.5f-32)/30,epsilon=1.f/30;
        float normalX=-(height(nx+epsilon,ny)-height(nx-epsilon,ny))/(2*epsilon);
        float normalY=-(height(nx,ny+epsilon)-height(nx,ny-epsilon))/(2*epsilon);
        const float length=std::sqrt(normalX*normalX+normalY*normalY+1);
        normalX/=length;normalY/=length;const float normalZ=1/length;
        const float diffuse=std::max(0.f,-.48f*normalX-.55f*normalY+.683f*normalZ);
        const float specular=.22f*std::pow(std::max(0.f,-.24f*normalX-.32f*normalY+.917f*normalZ),42.f);
        float shadow=0;
        for(int dy=-2;dy<=2;++dy)for(int dx=-2;dx<=2;++dx) {
            const int sx=x-2+dx,sy=y-3+dy;
            if(sx>=0&&sy>=0&&sx<ItemIconSize&&sy<ItemIconSize)
                shadow+=source[(sy*ItemIconSize+sx)*4+3]/(255.f*25);
        }
        const float alpha=source[at+3]/255.f,outAlpha=alpha+.28f*shadow*(1-alpha);
        if(outAlpha<=0)continue;
        for(int channel=0;channel<3;++channel) {
            const float lit=std::min(255.f,source[at+channel]*(.48f+.52f*diffuse)+255*specular);
            result[at+channel]=static_cast<unsigned char>(std::clamp(lit*alpha/outAlpha,0.f,255.f));
        }
        result[at+3]=static_cast<unsigned char>(std::clamp(outAlpha*255,0.f,255.f));
    }
    return result;
}
} // namespace bomber
