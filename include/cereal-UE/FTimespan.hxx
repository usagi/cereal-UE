#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FTimespan& in )
  {
    return ue_detail::fstring_to_utf8( in.ToString() );
  }

  template < typename A >
  inline void load_minimal( const A&, FTimespan& out, const std::string& v )
  {
    if ( ! FTimespan::Parse( ue_detail::utf8_to_fstring( v ), out ) )
      out = FTimespan::Zero();
  }
}
