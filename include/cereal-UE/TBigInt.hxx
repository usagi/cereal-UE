#pragma once
#include "detail/Config.hxx"

#if defined( __has_include )
  #if __has_include( "Math/BigInt.h" )
    #include "Math/BigInt.h"
  #endif
#endif

namespace cereal
{
  template < typename A, int32 B, bool S >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TBigInt< B, S >& in )
  {
    a( make_nvp( "hex", ue_detail::fstring_to_utf8( in.ToString() ) ) );
  }

  template < typename A, int32 B, bool S >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TBigInt< B, S >& out )
  {
    std::string buffer;
    a( make_nvp( "hex", buffer ) );
    out.Parse( ue_detail::utf8_to_fstring( buffer ) );
  }
}
