#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FName& in )
  {
    return ue_detail::fstring_to_utf8( in.ToString() );
  }

  template < typename A >
  inline void load_minimal( const A&, FName& out, const std::string& v )
  {
    out = FName( *ue_detail::utf8_to_fstring( v ) );
  }
}
