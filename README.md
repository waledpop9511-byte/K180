# SilkroadKit

# Installing dependencies

* Visual Studio 2005 (Only c++ needed)
* MSBuild required is v4.0 (so that you can build projects targetting MSVC8 within Visual Studio 2022). 
 To get it, Microsoft Visual Studio 2010 has to be installed (you only need c++ and c# from its 'features')
You can get Visual Studio 2005 and 2010 at https://archive.org/details/dev-microsoft-visual-studio-2005-2015-Pro. Only build related components are required, so
you don't need to 'activate' those (install and forget about it, I highly doubt you will be actually using those old IDEs hehe).


* Install DirectX August 2009 SDK
https://archive.org/download/dxsdk_aug09/DXSDK_Aug09.exe

* Copy v80 folder to C:\Program Files (x86)\MSBuild\Microsoft.Cpp\v4.0\Platforms\Win32\PlatformToolsets

* Comment C:\Program Files (x86)\Microsoft SDKs\Windows\v7.1A\Include\ObjBase.h line 239

# Building client library

Building client lib:
* Build oshgui dependencies (build misc\OSHGui\Dependencies\Source\OSHGuiDependencies.2019.sln) (Release, Win32)
* Build OSHGui static library (from SilkroadKit sln)

Now, you are able to build the client lib.
