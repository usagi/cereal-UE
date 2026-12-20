#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <type_traits>

#if !defined( CEREAL_UE_VERSION_MAJOR )
  #if defined( ENGINE_MAJOR_VERSION )
    #define CEREAL_UE_VERSION_MAJOR ENGINE_MAJOR_VERSION
  #elif defined( __has_include )
    #if __has_include( "Runtime/Launch/Resources/Version.h" )
      #include "Runtime/Launch/Resources/Version.h"
      #define CEREAL_UE_VERSION_MAJOR ENGINE_MAJOR_VERSION
    #elif __has_include( "Launch/Resources/Version.h" )
      #include "Launch/Resources/Version.h"
      #define CEREAL_UE_VERSION_MAJOR ENGINE_MAJOR_VERSION
    #endif
  #endif
#endif

#if !defined( CEREAL_UE_VERSION_MAJOR )
  #define CEREAL_UE_VERSION_MAJOR 5
#endif

#define CEREAL_UE_IS_UE5 ( CEREAL_UE_VERSION_MAJOR >= 5 )

namespace cereal
{
  namespace ue_detail
  {
    inline std::string fstring_to_utf8( const FString& in )
    {
      if ( in.IsEmpty() )
        return std::string();
      FTCHARToUTF8 conv( *in, in.Len() );
      return std::string(
        reinterpret_cast< const char* >( conv.Get() ),
        static_cast< std::size_t >( conv.Length() )
      );
    }

    inline FString utf8_to_fstring( const std::string& v )
    {
      if ( v.empty() )
        return FString();
      FUTF8ToTCHAR conv( v.data(), static_cast< int32 >( v.size() ) );
      return FString( conv.Length(), conv.Get() );
    }
  }
}
