#pragma once

namespace cereal
{
  // Wire-identical to cereal's std::optional<T> ("nullopt" + "data")
  template < typename A, typename T >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TOptional< T >& in )
  {
    if ( ! in.IsSet() )
    {
      a( make_nvp( "nullopt", true ) );
    }
    else
    {
      a
      ( make_nvp( "nullopt", false )
      , make_nvp( "data", in.GetValue() )
      );
    }
  }

  template < typename A, typename T >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TOptional< T >& out )
  {
    bool nullopt = true;
    a( make_nvp( "nullopt", nullopt ) );
    if ( nullopt )
    {
      out.Reset();
    }
    else
    {
      T value;
      a( make_nvp( "data", value ) );
      out = MoveTemp( value );
    }
  }
}
