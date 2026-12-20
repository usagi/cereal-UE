#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FString& in )
  {
    return ue_detail::fstring_to_utf8( in );
  }

  template < typename A >
  inline void load_minimal( const A&, FString& out, const std::string& v )
  {
    out = ue_detail::utf8_to_fstring( v );
  }
}
