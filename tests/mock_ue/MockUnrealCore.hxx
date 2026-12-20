#pragma once
// Self-contained mock of Unreal Engine 4 & Unreal Engine 5 Core types
// for standalone C++17 / C++20 unit testing and CI without requiring Unreal Engine installation.
// Supports both ENGINE_MAJOR_VERSION == 4 (float math) and ENGINE_MAJOR_VERSION == 5 (LWC double + float templates).

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iomanip>
#include <map>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#if !defined( ENGINE_MAJOR_VERSION )
  #define ENGINE_MAJOR_VERSION 5
#endif

using int8   = std::int8_t;
using uint8  = std::uint8_t;
using int16  = std::int16_t;
using uint16 = std::uint16_t;
using int32  = std::int32_t;
using uint32 = std::uint32_t;
using int64  = std::int64_t;
using uint64 = std::uint64_t;
using TCHAR  = char16_t;

template < typename T >
constexpr std::remove_reference_t< T >&& MoveTemp( T&& v ) noexcept
{
  return static_cast< std::remove_reference_t< T >&& >( v );
}

// Minimal UTF-8 <-> UTF-16 (char16_t) conversion matching UE's FTCHARToUTF8 / FUTF8ToTCHAR API
namespace mock_utf
{
  inline std::string u16_to_u8( const char16_t* src, int32 len )
  {
    std::string out;
    for ( int32 i = 0; i < len; )
    {
      std::uint32_t cp = src[ i++ ];
      if ( cp >= 0xD800u && cp <= 0xDBFFu && i < len )
      {
        const std::uint32_t low = src[ i ];
        if ( low >= 0xDC00u && low <= 0xDFFFu )
        {
          ++i;
          cp = 0x10000u + ( ( ( cp - 0xD800u ) << 10 ) | ( low - 0xDC00u ) );
        }
      }
      if ( cp < 0x80u )
      {
        out.push_back( static_cast< char >( cp ) );
      }
      else if ( cp < 0x800u )
      {
        out.push_back( static_cast< char >( 0xC0u | ( cp >> 6 ) ) );
        out.push_back( static_cast< char >( 0x80u | ( cp & 0x3Fu ) ) );
      }
      else if ( cp < 0x10000u )
      {
        out.push_back( static_cast< char >( 0xE0u | ( cp >> 12 ) ) );
        out.push_back( static_cast< char >( 0x80u | ( ( cp >> 6 ) & 0x3Fu ) ) );
        out.push_back( static_cast< char >( 0x80u | ( cp & 0x3Fu ) ) );
      }
      else
      {
        out.push_back( static_cast< char >( 0xF0u | ( cp >> 18 ) ) );
        out.push_back( static_cast< char >( 0x80u | ( ( cp >> 12 ) & 0x3Fu ) ) );
        out.push_back( static_cast< char >( 0x80u | ( ( cp >> 6 ) & 0x3Fu ) ) );
        out.push_back( static_cast< char >( 0x80u | ( cp & 0x3Fu ) ) );
      }
    }
    return out;
  }

  inline std::u16string u8_to_u16( const char* src, int32 len )
  {
    std::u16string out;
    int32 i = 0;
    while ( i < len )
    {
      const std::uint8_t b0 = static_cast< std::uint8_t >( src[ i++ ] );
      std::uint32_t cp = 0;
      if ( b0 < 0x80u )
      {
        cp = b0;
      }
      else if ( ( b0 & 0xE0u ) == 0xC0u && i < len )
      {
        cp = ( ( b0 & 0x1Fu ) << 6 ) | ( static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu );
      }
      else if ( ( b0 & 0xF0u ) == 0xE0u && i + 1 < len )
      {
        const std::uint32_t b1 = static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu;
        const std::uint32_t b2 = static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu;
        cp = ( ( b0 & 0x0Fu ) << 12 ) | ( b1 << 6 ) | b2;
      }
      else if ( ( b0 & 0xF8u ) == 0xF0u && i + 2 < len )
      {
        const std::uint32_t b1 = static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu;
        const std::uint32_t b2 = static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu;
        const std::uint32_t b3 = static_cast< std::uint8_t >( src[ i++ ] ) & 0x3Fu;
        cp = ( ( b0 & 0x07u ) << 18 ) | ( b1 << 12 ) | ( b2 << 6 ) | b3;
      }
      if ( cp < 0x10000u )
      {
        out.push_back( static_cast< char16_t >( cp ) );
      }
      else
      {
        cp -= 0x10000u;
        out.push_back( static_cast< char16_t >( 0xD800u + ( cp >> 10 ) ) );
        out.push_back( static_cast< char16_t >( 0xDC00u + ( cp & 0x3FFu ) ) );
      }
    }
    return out;
  }
}

class FTCHARToUTF8
{
  std::string buf_;
public:
  FTCHARToUTF8( const TCHAR* src, int32 len ) : buf_( mock_utf::u16_to_u8( src, len ) ) {}
  const char* Get() const { return buf_.data(); }
  int32 Length() const { return static_cast< int32 >( buf_.size() ); }
};

class FUTF8ToTCHAR
{
  std::u16string buf_;
public:
  FUTF8ToTCHAR( const char* src, int32 len ) : buf_( mock_utf::u8_to_u16( src, len ) ) {}
  const TCHAR* Get() const { return buf_.data(); }
  int32 Length() const { return static_cast< int32 >( buf_.size() ); }
};

class FString
{
  std::u16string data_;
public:
  FString() = default;
  FString( const TCHAR* s ) : data_( s ? s : u"" ) {}
  FString( int32 count, const TCHAR* s ) : data_( s, static_cast< std::size_t >( count ) ) {}
  static FString FromUtf8( const std::string& s )
  {
    FUTF8ToTCHAR conv( s.data(), static_cast< int32 >( s.size() ) );
    return FString( conv.Length(), conv.Get() );
  }
  std::string ToUtf8() const
  {
    FTCHARToUTF8 conv( data_.data(), static_cast< int32 >( data_.size() ) );
    return std::string( conv.Get(), static_cast< std::size_t >( conv.Length() ) );
  }
  bool IsEmpty() const { return data_.empty(); }
  int32 Len() const { return static_cast< int32 >( data_.size() ); }
  const TCHAR* operator*() const { return data_.c_str(); }
  bool operator==( const FString& o ) const { return data_ == o.data_; }
  bool operator!=( const FString& o ) const { return data_ != o.data_; }
  bool operator<( const FString& o ) const { return data_ < o.data_; }
};

class FName
{
  FString name_;
public:
  FName() = default;
  explicit FName( const TCHAR* s ) : name_( s ) {}
  explicit FName( const FString& s ) : name_( s ) {}
  FString ToString() const { return name_; }
  bool operator==( const FName& o ) const { return name_ == o.name_; }
  bool operator!=( const FName& o ) const { return name_ != o.name_; }
};

class FText
{
  FString text_;
public:
  FText() = default;
  static FText FromString( const FString& s ) { FText t; t.text_ = s; return t; }
  const FString& ToString() const { return text_; }
  bool EqualTo( const FText& o ) const { return text_ == o.text_; }
};

struct FGuid
{
  uint32 A = 0, B = 0, C = 0, D = 0;
  FGuid() = default;
  FGuid( uint32 a, uint32 b, uint32 c, uint32 d ) : A( a ), B( b ), C( c ), D( d ) {}
  void Invalidate() { A = B = C = D = 0; }
  bool IsValid() const { return ( A | B | C | D ) != 0; }
  bool operator==( const FGuid& o ) const { return A == o.A && B == o.B && C == o.C && D == o.D; }
  static bool Parse( const FString& s, FGuid& out )
  {
    std::string u8 = s.ToUtf8();
    std::string hex;
    for ( char ch : u8 )
    {
      if ( ch != '-' && ch != '{' && ch != '}' )
        hex.push_back( ch );
    }
    if ( hex.size() != 32 )
      return false;
    try
    {
      out.A = static_cast< uint32 >( std::stoul( hex.substr( 0, 8 ), nullptr, 16 ) );
      out.B = static_cast< uint32 >( std::stoul( hex.substr( 8, 8 ), nullptr, 16 ) );
      out.C = static_cast< uint32 >( std::stoul( hex.substr( 16, 8 ), nullptr, 16 ) );
      out.D = static_cast< uint32 >( std::stoul( hex.substr( 24, 8 ), nullptr, 16 ) );
      return true;
    }
    catch ( ... )
    {
      return false;
    }
  }
};

struct FSoftObjectPath
{
  FString path_;
  FSoftObjectPath() = default;
  explicit FSoftObjectPath( const FString& p ) : path_( p ) {}
  void SetPath( const FString& p ) { path_ = p; }
  FString ToString() const { return path_; }
  bool operator==( const FSoftObjectPath& o ) const { return path_ == o.path_; }
};

template < typename T >
class TSoftObjectPtr
{
  FSoftObjectPath path_;
public:
  TSoftObjectPtr() = default;
  explicit TSoftObjectPtr( const FSoftObjectPath& p ) : path_( p ) {}
  const FSoftObjectPath& ToSoftObjectPath() const { return path_; }
  bool operator==( const TSoftObjectPtr& o ) const { return path_ == o.path_; }
};

struct FDateTime
{
  FString iso_;
  FDateTime() : iso_( u"1970-01-01T00:00:00.000Z" ) {}
  explicit FDateTime( int64 ) : iso_( u"1970-01-01T00:00:00.000Z" ) {}
  explicit FDateTime( const FString& iso ) : iso_( iso ) {}
  FString ToIso8601() const { return iso_; }
  static bool ParseIso8601( const TCHAR* s, FDateTime& out )
  {
    FString fs( s );
    if ( fs.IsEmpty() ) return false;
    out.iso_ = fs;
    return true;
  }
  bool operator==( const FDateTime& o ) const { return iso_ == o.iso_; }
};

struct FTimespan
{
  FString repr_;
  FTimespan() : repr_( u"+00:00:00.000" ) {}
  explicit FTimespan( const FString& r ) : repr_( r ) {}
  static FTimespan Zero() { return FTimespan(); }
  FString ToString() const { return repr_; }
  static bool Parse( const FString& s, FTimespan& out )
  {
    if ( s.IsEmpty() ) return false;
    out.repr_ = s;
    return true;
  }
  bool operator==( const FTimespan& o ) const { return repr_ == o.repr_; }
};

struct FColor
{
  uint8 R = 0, G = 0, B = 0, A = 255;
  FColor() = default;
  FColor( uint8 r, uint8 g, uint8 b, uint8 a = 255 ) : R( r ), G( g ), B( b ), A( a ) {}
  bool operator==( const FColor& o ) const { return R == o.R && G == o.G && B == o.B && A == o.A; }
};

struct FLinearColor
{
  float R = 0, G = 0, B = 0, A = 1.0f;
  FLinearColor() = default;
  FLinearColor( float r, float g, float b, float a = 1.0f ) : R( r ), G( g ), B( b ), A( a ) {}
  bool operator==( const FLinearColor& o ) const
  {
    return std::fabs( R - o.R ) < 1e-5f && std::fabs( G - o.G ) < 1e-5f
        && std::fabs( B - o.B ) < 1e-5f && std::fabs( A - o.A ) < 1e-5f;
  }
};

// Containers & Utility Templates
struct FDefaultAllocator {};
struct FDefaultSetAllocator {};
template < typename E > struct DefaultKeyFuncs {};

template < typename E, typename L = FDefaultAllocator >
class TArray
{
  using StorageType = std::conditional_t< std::is_same_v< E, bool >, uint8, E >;
  std::vector< StorageType > vec_;
public:
  TArray() = default;
  TArray( std::initializer_list< E > init )
  {
    vec_.reserve( init.size() );
    for ( const auto& item : init )
      vec_.push_back( static_cast< StorageType >( item ) );
  }
  int32 Num() const { return static_cast< int32 >( vec_.size() ); }
  void SetNum( int32 n ) { vec_.resize( static_cast< std::size_t >( n ) ); }
  void Add( const E& e ) { vec_.push_back( static_cast< StorageType >( e ) ); }
  E* GetData() { return reinterpret_cast< E* >( vec_.data() ); }
  const E* GetData() const { return reinterpret_cast< const E* >( vec_.data() ); }
  E& operator[]( int32 i ) { return reinterpret_cast< E& >( vec_[ static_cast< std::size_t >( i ) ] ); }
  const E& operator[]( int32 i ) const { return reinterpret_cast< const E& >( vec_[ static_cast< std::size_t >( i ) ] ); }
  auto begin() { return GetData(); }
  auto end() { return GetData() + vec_.size(); }
  auto begin() const { return GetData(); }
  auto end() const { return GetData() + vec_.size(); }
  bool operator==( const TArray& o ) const { return vec_ == o.vec_; }
};

template < typename E, typename K = DefaultKeyFuncs< E >, typename L = FDefaultSetAllocator >
class TSet
{
  std::set< E > set_;
public:
  TSet() = default;
  TSet( std::initializer_list< E > init ) : set_( init ) {}
  int32 Num() const { return static_cast< int32 >( set_.size() ); }
  void Empty() { set_.clear(); }
  void Reserve( int32 ) {}
  void Emplace( E&& e ) { set_.insert( std::move( e ) ); }
  bool Contains( const E& e ) const { return set_.find( e ) != set_.end(); }
  auto begin() const { return set_.begin(); }
  auto end() const { return set_.end(); }
  bool operator==( const TSet& o ) const { return set_ == o.set_; }
};

template < typename K, typename V >
struct TTuple
{
  K Key{};
  V Value{};
  TTuple() = default;
  TTuple( K k, V v ) : Key( std::move( k ) ), Value( std::move( v ) ) {}
  bool operator==( const TTuple& o ) const { return Key == o.Key && Value == o.Value; }
};

template < typename K, typename V >
using TPair = TTuple< K, V >;

template < typename K, typename V, typename L = FDefaultSetAllocator, typename F = DefaultKeyFuncs< K > >
class TMap
{
  std::vector< TPair< K, V > > items_;
public:
  int32 Num() const { return static_cast< int32 >( items_.size() ); }
  void Empty() { items_.clear(); }
  void Reserve( int32 n ) { items_.reserve( static_cast< std::size_t >( n ) ); }
  void Emplace( K k, V v )
  {
    for ( auto& it : items_ )
    {
      if ( it.Key == k ) { it.Value = std::move( v ); return; }
    }
    items_.emplace_back( std::move( k ), std::move( v ) );
  }
  const V* Find( const K& k ) const
  {
    for ( const auto& it : items_ )
      if ( it.Key == k ) return &it.Value;
    return nullptr;
  }
  auto begin() const { return items_.begin(); }
  auto end() const { return items_.end(); }
  bool operator==( const TMap& o ) const
  {
    if ( Num() != o.Num() ) return false;
    for ( const auto& p : items_ )
    {
      const V* ov = o.Find( p.Key );
      if ( !ov || !( *ov == p.Value ) ) return false;
    }
    return true;
  }
};

template < typename T >
class TOptional
{
  std::optional< T > opt_;
public:
  TOptional() = default;
  TOptional( const T& v ) : opt_( v ) {}
  TOptional( T&& v ) : opt_( std::move( v ) ) {}
  bool IsSet() const { return opt_.has_value(); }
  const T& GetValue() const { return *opt_; }
  void Reset() { opt_.reset(); }
  bool operator==( const TOptional& o ) const { return opt_ == o.opt_; }
};

template < typename E >
struct TInterval
{
  E Min{}, Max{};
  TInterval() = default;
  TInterval( E mn, E mx ) : Min( mn ), Max( mx ) {}
  bool operator==( const TInterval& o ) const { return Min == o.Min && Max == o.Max; }
};
using FFloatInterval = TInterval< float >;
using FInt32Interval = TInterval< int32 >;

template < int32 Bits, bool bSigned = true >
class TBigInt
{
  FString hex_;
public:
  TBigInt() : hex_( u"0x0" ) {}
  void Parse( const FString& s ) { hex_ = s; }
  FString ToString() const { return hex_; }
  bool operator==( const TBigInt& o ) const { return hex_ == o.hex_; }
};

#if ENGINE_MAJOR_VERSION >= 5
// =========================================================
// Unreal Engine 5 Large World Coordinates (UE::Math::T*<T>)
// =========================================================
namespace UE
{
  namespace Math
  {
    template < typename T >
    struct TVector
    {
      T X = 0, Y = 0, Z = 0;
      TVector() = default;
      TVector( T x, T y, T z ) : X( x ), Y( y ), Z( z ) {}
      bool operator==( const TVector& o ) const
      {
        return std::fabs( X - o.X ) <= T( 1e-5 ) && std::fabs( Y - o.Y ) <= T( 1e-5 ) && std::fabs( Z - o.Z ) <= T( 1e-5 );
      }
    };

    template < typename T >
    struct TVector2
    {
      T X = 0, Y = 0;
      TVector2() = default;
      TVector2( T x, T y ) : X( x ), Y( y ) {}
      bool operator==( const TVector2& o ) const
      {
        return std::fabs( X - o.X ) <= T( 1e-5 ) && std::fabs( Y - o.Y ) <= T( 1e-5 );
      }
    };

    template < typename T >
    struct TVector4
    {
      T X = 0, Y = 0, Z = 0, W = 0;
      TVector4() = default;
      TVector4( T x, T y, T z, T w ) : X( x ), Y( y ), Z( z ), W( w ) {}
      bool operator==( const TVector4& o ) const
      {
        return std::fabs( X - o.X ) <= T( 1e-5 ) && std::fabs( Y - o.Y ) <= T( 1e-5 )
            && std::fabs( Z - o.Z ) <= T( 1e-5 ) && std::fabs( W - o.W ) <= T( 1e-5 );
      }
    };

    template < typename T >
    struct TQuat
    {
      T X = 0, Y = 0, Z = 0, W = 1;
      TQuat() = default;
      TQuat( T x, T y, T z, T w ) : X( x ), Y( y ), Z( z ), W( w ) {}
      bool operator==( const TQuat& o ) const
      {
        return std::fabs( X - o.X ) <= T( 1e-5 ) && std::fabs( Y - o.Y ) <= T( 1e-5 )
            && std::fabs( Z - o.Z ) <= T( 1e-5 ) && std::fabs( W - o.W ) <= T( 1e-5 );
      }
    };

    template < typename T >
    struct TRotator
    {
      T Pitch = 0, Yaw = 0, Roll = 0;
      TRotator() = default;
      TRotator( T p, T y, T r ) : Pitch( p ), Yaw( y ), Roll( r ) {}
      bool operator==( const TRotator& o ) const
      {
        return std::fabs( Pitch - o.Pitch ) <= T( 1e-5 ) && std::fabs( Yaw - o.Yaw ) <= T( 1e-5 ) && std::fabs( Roll - o.Roll ) <= T( 1e-5 );
      }
    };

    // Mimics SIMD ENABLE_VECTORIZED_TRANSFORM where fields are PRIVATE!
    template < typename T >
    class TTransform
    {
      TQuat< T > rot_{};
      TVector< T > trans_{};
      TVector< T > scale_{ T( 1 ), T( 1 ), T( 1 ) };
    public:
      TTransform() = default;
      TTransform( const TQuat< T >& r, const TVector< T >& tr, const TVector< T >& sc )
        : rot_( r ), trans_( tr ), scale_( sc ) {}
      const TQuat< T >& GetRotation() const { return rot_; }
      const TVector< T >& GetTranslation() const { return trans_; }
      const TVector< T >& GetScale3D() const { return scale_; }
      void SetComponents( const TQuat< T >& r, const TVector< T >& tr, const TVector< T >& sc )
      {
        rot_ = r; trans_ = tr; scale_ = sc;
      }
      bool operator==( const TTransform& o ) const { return rot_ == o.rot_ && trans_ == o.trans_ && scale_ == o.scale_; }
    };

    template < typename T >
    struct TBox
    {
      TVector< T > Min{}, Max{};
      uint8 IsValid = 0;
      TBox() = default;
      TBox( const TVector< T >& mn, const TVector< T >& mx, uint8 valid = 1 ) : Min( mn ), Max( mx ), IsValid( valid ) {}
      bool operator==( const TBox& o ) const { return IsValid == o.IsValid && Min == o.Min && Max == o.Max; }
    };

    template < typename T >
    struct TBox2
    {
      TVector2< T > Min{}, Max{};
      bool bIsValid = false;
      TBox2() = default;
      TBox2( const TVector2< T >& mn, const TVector2< T >& mx, bool valid = true ) : Min( mn ), Max( mx ), bIsValid( valid ) {}
      bool operator==( const TBox2& o ) const { return bIsValid == o.bIsValid && Min == o.Min && Max == o.Max; }
    };

    template < typename T, typename TExtent >
    struct TBoxSphereBounds
    {
      TVector< T > Origin{};
      TVector< TExtent > BoxExtent{};
      TExtent SphereRadius = 0;
      TBoxSphereBounds() = default;
      TBoxSphereBounds( const TVector< T >& o, const TVector< TExtent >& e, TExtent r ) : Origin( o ), BoxExtent( e ), SphereRadius( r ) {}
      bool operator==( const TBoxSphereBounds& o ) const
      {
        return Origin == o.Origin && BoxExtent == o.BoxExtent && std::fabs( SphereRadius - o.SphereRadius ) <= TExtent( 1e-5 );
      }
    };

    template < typename T >
    struct TSphere
    {
      TVector< T > Center{};
      T W = 0;
      TSphere() = default;
      TSphere( const TVector< T >& c, T w ) : Center( c ), W( w ) {}
      bool operator==( const TSphere& o ) const { return Center == o.Center && std::fabs( W - o.W ) <= T( 1e-5 ); }
    };

    template < typename T >
    struct TPlane : public TVector< T >
    {
      T W = 0;
      TPlane() = default;
      TPlane( T x, T y, T z, T w ) : TVector< T >( x, y, z ), W( w ) {}
      bool operator==( const TPlane& o ) const { return static_cast< const TVector< T >& >( *this ) == static_cast< const TVector< T >& >( o ) && std::fabs( W - o.W ) <= T( 1e-5 ); }
    };

    template < typename T >
    struct TMatrix
    {
      T M[ 4 ][ 4 ]{};
      static TMatrix Identity()
      {
        TMatrix m{};
        m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = T( 1 );
        return m;
      }
      bool operator==( const TMatrix& o ) const
      {
        for ( int r = 0; r < 4; ++r )
          for ( int c = 0; c < 4; ++c )
            if ( std::fabs( M[ r ][ c ] - o.M[ r ][ c ] ) > T( 1e-5 ) ) return false;
        return true;
      }
    };

    template < typename IntType >
    struct TIntPoint
    {
      IntType X = 0, Y = 0;
      TIntPoint() = default;
      TIntPoint( IntType x, IntType y ) : X( x ), Y( y ) {}
      bool operator==( const TIntPoint& o ) const { return X == o.X && Y == o.Y; }
    };

    template < typename IntType >
    struct TIntVector2
    {
      IntType X = 0, Y = 0;
      TIntVector2() = default;
      TIntVector2( IntType x, IntType y ) : X( x ), Y( y ) {}
      bool operator==( const TIntVector2& o ) const { return X == o.X && Y == o.Y; }
    };

    template < typename IntType >
    struct TIntVector3
    {
      IntType X = 0, Y = 0, Z = 0;
      TIntVector3() = default;
      TIntVector3( IntType x, IntType y, IntType z ) : X( x ), Y( y ), Z( z ) {}
      bool operator==( const TIntVector3& o ) const { return X == o.X && Y == o.Y && Z == o.Z; }
    };

    template < typename IntType >
    struct TIntVector4
    {
      IntType X = 0, Y = 0, Z = 0, W = 0;
      TIntVector4() = default;
      TIntVector4( IntType x, IntType y, IntType z, IntType w ) : X( x ), Y( y ), Z( z ), W( w ) {}
      bool operator==( const TIntVector4& o ) const { return X == o.X && Y == o.Y && Z == o.Z && W == o.W; }
    };

    template < typename IntType >
    struct TIntRect
    {
      TIntPoint< IntType > Min{}, Max{};
      TIntRect() = default;
      TIntRect( TIntPoint< IntType > mn, TIntPoint< IntType > mx ) : Min( mn ), Max( mx ) {}
      bool operator==( const TIntRect& o ) const { return Min == o.Min && Max == o.Max; }
    };
  }
}

using FVector   = UE::Math::TVector< double >;
using FVector3d = UE::Math::TVector< double >;
using FVector3f = UE::Math::TVector< float >;

using FVector2D = UE::Math::TVector2< double >;
using FVector2d = UE::Math::TVector2< double >;
using FVector2f = UE::Math::TVector2< float >;

using FVector4  = UE::Math::TVector4< double >;
using FVector4d = UE::Math::TVector4< double >;
using FVector4f = UE::Math::TVector4< float >;

using FQuat   = UE::Math::TQuat< double >;
using FQuat4d = UE::Math::TQuat< double >;
using FQuat4f = UE::Math::TQuat< float >;

using FRotator   = UE::Math::TRotator< double >;
using FRotator3d = UE::Math::TRotator< double >;
using FRotator3f = UE::Math::TRotator< float >;

using FTransform   = UE::Math::TTransform< double >;
using FTransform3d = UE::Math::TTransform< double >;
using FTransform3f = UE::Math::TTransform< float >;

using FBox   = UE::Math::TBox< double >;
using FBox3d = UE::Math::TBox< double >;
using FBox3f = UE::Math::TBox< float >;

using FBox2D = UE::Math::TBox2< double >;
using FBox2d = UE::Math::TBox2< double >;
using FBox2f = UE::Math::TBox2< float >;

using FBoxSphereBounds        = UE::Math::TBoxSphereBounds< double, double >;
using FCompactBoxSphereBounds = UE::Math::TBoxSphereBounds< double, float >;

using FSphere   = UE::Math::TSphere< double >;
using FSphere3f = UE::Math::TSphere< float >;

using FPlane   = UE::Math::TPlane< double >;
using FPlane4f = UE::Math::TPlane< float >;

using FMatrix    = UE::Math::TMatrix< double >;
using FMatrix44f = UE::Math::TMatrix< float >;

using FIntPoint    = UE::Math::TIntPoint< int32 >;
using FUintPoint   = UE::Math::TIntPoint< uint32 >;
using FIntVector   = UE::Math::TIntVector3< int32 >;
using FIntVector2  = UE::Math::TIntVector2< int32 >;
using FIntVector4  = UE::Math::TIntVector4< int32 >;
using FUintVector4 = UE::Math::TIntVector4< uint32 >;
using FIntRect     = UE::Math::TIntRect< int32 >;

template < typename T >
class TMatrix2x2
{
  T m00_ = 1, m01_ = 0, m10_ = 0, m11_ = 1;
public:
  TMatrix2x2() = default;
  TMatrix2x2( T a, T b, T c, T d ) : m00_( a ), m01_( b ), m10_( c ), m11_( d ) {}
  void GetMatrix( T& a, T& b, T& c, T& d ) const { a = m00_; b = m01_; c = m10_; d = m11_; }
  bool operator==( const TMatrix2x2& o ) const
  {
    return std::fabs( m00_ - o.m00_ ) <= T( 1e-5 ) && std::fabs( m01_ - o.m01_ ) <= T( 1e-5 )
        && std::fabs( m10_ - o.m10_ ) <= T( 1e-5 ) && std::fabs( m11_ - o.m11_ ) <= T( 1e-5 );
  }
};
using FMatrix2x2  = TMatrix2x2< float >;
using FMatrix2x2d = TMatrix2x2< double >;

template < typename T >
class TQuat2
{
  UE::Math::TVector2< T > v_{ T( 1 ), T( 0 ) };
public:
  TQuat2() = default;
  explicit TQuat2( const UE::Math::TVector2< T >& v ) : v_( v ) {}
  const UE::Math::TVector2< T >& GetVector() const { return v_; }
  bool operator==( const TQuat2& o ) const { return v_ == o.v_; }
};
using FQuat2D = TQuat2< float >;

template < typename T >
class TScale
{
  UE::Math::TVector< T > v_{ T( 1 ), T( 1 ), T( 1 ) };
public:
  TScale() = default;
  explicit TScale( const UE::Math::TVector< T >& v ) : v_( v ) {}
  const UE::Math::TVector< T >& GetVector() const { return v_; }
  bool operator==( const TScale& o ) const { return v_ == o.v_; }
};
using FScale = TScale< double >;

template < typename T >
class TScale2
{
  UE::Math::TVector2< T > v_{ T( 1 ), T( 1 ) };
public:
  TScale2() = default;
  explicit TScale2( const UE::Math::TVector2< T >& v ) : v_( v ) {}
  const UE::Math::TVector2< T >& GetVector() const { return v_; }
  bool operator==( const TScale2& o ) const { return v_ == o.v_; }
};
using FScale2D = TScale2< float >;

template < typename T >
class TShear2
{
  UE::Math::TVector2< T > v_{ T( 0 ), T( 0 ) };
public:
  TShear2() = default;
  explicit TShear2( const UE::Math::TVector2< T >& v ) : v_( v ) {}
  const UE::Math::TVector2< T >& GetVector() const { return v_; }
  bool operator==( const TShear2& o ) const { return v_ == o.v_; }
};
using FShear2D = TShear2< float >;

#else
// ==========================================
// Unreal Engine 4 Classic Single-Float Types
// ==========================================
struct FVector
{
  float X = 0, Y = 0, Z = 0;
  FVector() = default;
  FVector( float x, float y, float z ) : X( x ), Y( y ), Z( z ) {}
  bool operator==( const FVector& o ) const { return std::fabs( X - o.X ) <= 1e-5f && std::fabs( Y - o.Y ) <= 1e-5f && std::fabs( Z - o.Z ) <= 1e-5f; }
};

struct FVector2D
{
  float X = 0, Y = 0;
  FVector2D() = default;
  FVector2D( float x, float y ) : X( x ), Y( y ) {}
  bool operator==( const FVector2D& o ) const { return std::fabs( X - o.X ) <= 1e-5f && std::fabs( Y - o.Y ) <= 1e-5f; }
};

struct FVector4
{
  float X = 0, Y = 0, Z = 0, W = 0;
  FVector4() = default;
  FVector4( float x, float y, float z, float w ) : X( x ), Y( y ), Z( z ), W( w ) {}
  bool operator==( const FVector4& o ) const
  {
    return std::fabs( X - o.X ) <= 1e-5f && std::fabs( Y - o.Y ) <= 1e-5f && std::fabs( Z - o.Z ) <= 1e-5f && std::fabs( W - o.W ) <= 1e-5f;
  }
};

struct FQuat
{
  float X = 0, Y = 0, Z = 0, W = 1;
  FQuat() = default;
  FQuat( float x, float y, float z, float w ) : X( x ), Y( y ), Z( z ), W( w ) {}
  bool operator==( const FQuat& o ) const
  {
    return std::fabs( X - o.X ) <= 1e-5f && std::fabs( Y - o.Y ) <= 1e-5f && std::fabs( Z - o.Z ) <= 1e-5f && std::fabs( W - o.W ) <= 1e-5f;
  }
};

struct FRotator
{
  float Pitch = 0, Yaw = 0, Roll = 0;
  FRotator() = default;
  FRotator( float p, float y, float r ) : Pitch( p ), Yaw( y ), Roll( r ) {}
  bool operator==( const FRotator& o ) const { return std::fabs( Pitch - o.Pitch ) <= 1e-5f && std::fabs( Yaw - o.Yaw ) <= 1e-5f && std::fabs( Roll - o.Roll ) <= 1e-5f; }
};

class FTransform
{
  FQuat rot_{};
  FVector trans_{};
  FVector scale_{ 1.0f, 1.0f, 1.0f };
public:
  FTransform() = default;
  FTransform( const FQuat& r, const FVector& tr, const FVector& sc ) : rot_( r ), trans_( tr ), scale_( sc ) {}
  const FQuat& GetRotation() const { return rot_; }
  const FVector& GetTranslation() const { return trans_; }
  const FVector& GetScale3D() const { return scale_; }
  void SetComponents( const FQuat& r, const FVector& tr, const FVector& sc ) { rot_ = r; trans_ = tr; scale_ = sc; }
  bool operator==( const FTransform& o ) const { return rot_ == o.rot_ && trans_ == o.trans_ && scale_ == o.scale_; }
};

struct FBox
{
  FVector Min{}, Max{};
  uint8 IsValid = 0;
  FBox() = default;
  FBox( const FVector& mn, const FVector& mx, uint8 valid = 1 ) : Min( mn ), Max( mx ), IsValid( valid ) {}
  bool operator==( const FBox& o ) const { return IsValid == o.IsValid && Min == o.Min && Max == o.Max; }
};

struct FBox2D
{
  FVector2D Min{}, Max{};
  bool bIsValid = false;
  FBox2D() = default;
  FBox2D( const FVector2D& mn, const FVector2D& mx, bool valid = true ) : Min( mn ), Max( mx ), bIsValid( valid ) {}
  bool operator==( const FBox2D& o ) const { return bIsValid == o.bIsValid && Min == o.Min && Max == o.Max; }
};

struct FBoxSphereBounds
{
  FVector Origin{}, BoxExtent{};
  float SphereRadius = 0;
  FBoxSphereBounds() = default;
  FBoxSphereBounds( const FVector& o, const FVector& e, float r ) : Origin( o ), BoxExtent( e ), SphereRadius( r ) {}
  bool operator==( const FBoxSphereBounds& o ) const { return Origin == o.Origin && BoxExtent == o.BoxExtent && std::fabs( SphereRadius - o.SphereRadius ) <= 1e-5f; }
};

struct FSphere
{
  FVector Center{};
  float W = 0;
  FSphere() = default;
  FSphere( const FVector& c, float w ) : Center( c ), W( w ) {}
  bool operator==( const FSphere& o ) const { return Center == o.Center && std::fabs( W - o.W ) <= 1e-5f; }
};

struct FPlane : public FVector
{
  float W = 0;
  FPlane() = default;
  FPlane( float x, float y, float z, float w ) : FVector( x, y, z ), W( w ) {}
  bool operator==( const FPlane& o ) const { return static_cast< const FVector& >( *this ) == static_cast< const FVector& >( o ) && std::fabs( W - o.W ) <= 1e-5f; }
};

struct FMatrix
{
  float M[ 4 ][ 4 ]{};
  static FMatrix Identity() { FMatrix m{}; m.M[0][0] = m.M[1][1] = m.M[2][2] = m.M[3][3] = 1.0f; return m; }
  bool operator==( const FMatrix& o ) const
  {
    for ( int r = 0; r < 4; ++r )
      for ( int c = 0; c < 4; ++c )
        if ( std::fabs( M[ r ][ c ] - o.M[ r ][ c ] ) > 1e-5f ) return false;
    return true;
  }
};

struct FIntPoint
{
  int32 X = 0, Y = 0;
  FIntPoint() = default;
  FIntPoint( int32 x, int32 y ) : X( x ), Y( y ) {}
  bool operator==( const FIntPoint& o ) const { return X == o.X && Y == o.Y; }
};

struct FIntVector
{
  int32 X = 0, Y = 0, Z = 0;
  FIntVector() = default;
  FIntVector( int32 x, int32 y, int32 z ) : X( x ), Y( y ), Z( z ) {}
  bool operator==( const FIntVector& o ) const { return X == o.X && Y == o.Y && Z == o.Z; }
};

struct FIntVector4
{
  int32 X = 0, Y = 0, Z = 0, W = 0;
  FIntVector4() = default;
  FIntVector4( int32 x, int32 y, int32 z, int32 w ) : X( x ), Y( y ), Z( z ), W( w ) {}
  bool operator==( const FIntVector4& o ) const { return X == o.X && Y == o.Y && Z == o.Z && W == o.W; }
};

struct FUintVector4
{
  uint32 X = 0, Y = 0, Z = 0, W = 0;
  FUintVector4() = default;
  FUintVector4( uint32 x, uint32 y, uint32 z, uint32 w ) : X( x ), Y( y ), Z( z ), W( w ) {}
  bool operator==( const FUintVector4& o ) const { return X == o.X && Y == o.Y && Z == o.Z && W == o.W; }
};

struct FIntRect
{
  FIntPoint Min{}, Max{};
  FIntRect() = default;
  FIntRect( FIntPoint mn, FIntPoint mx ) : Min( mn ), Max( mx ) {}
  bool operator==( const FIntRect& o ) const { return Min == o.Min && Max == o.Max; }
};

class FMatrix2x2
{
  float m00_ = 1, m01_ = 0, m10_ = 0, m11_ = 1;
public:
  FMatrix2x2() = default;
  FMatrix2x2( float a, float b, float c, float d ) : m00_( a ), m01_( b ), m10_( c ), m11_( d ) {}
  void GetMatrix( float& a, float& b, float& c, float& d ) const { a = m00_; b = m01_; c = m10_; d = m11_; }
  bool operator==( const FMatrix2x2& o ) const
  {
    return std::fabs( m00_ - o.m00_ ) <= 1e-5f && std::fabs( m01_ - o.m01_ ) <= 1e-5f
        && std::fabs( m10_ - o.m10_ ) <= 1e-5f && std::fabs( m11_ - o.m11_ ) <= 1e-5f;
  }
};

class FQuat2D
{
  FVector2D v_{ 1.0f, 0.0f };
public:
  FQuat2D() = default;
  explicit FQuat2D( const FVector2D& v ) : v_( v ) {}
  const FVector2D& GetVector() const { return v_; }
  bool operator==( const FQuat2D& o ) const { return v_ == o.v_; }
};

class FScale
{
  FVector v_{ 1.0f, 1.0f, 1.0f };
public:
  FScale() = default;
  explicit FScale( const FVector& v ) : v_( v ) {}
  const FVector& GetVector() const { return v_; }
  bool operator==( const FScale& o ) const { return v_ == o.v_; }
};

class FScale2D
{
  FVector2D v_{ 1.0f, 1.0f };
public:
  FScale2D() = default;
  explicit FScale2D( const FVector2D& v ) : v_( v ) {}
  const FVector2D& GetVector() const { return v_; }
  bool operator==( const FScale2D& o ) const { return v_ == o.v_; }
};

class FShear2D
{
  FVector2D v_{ 0.0f, 0.0f };
public:
  FShear2D() = default;
  explicit FShear2D( const FVector2D& v ) : v_( v ) {}
  const FVector2D& GetVector() const { return v_; }
  bool operator==( const FShear2D& o ) const { return v_ == o.v_; }
};
#endif

// Common composite shapes present in both UE4 and UE5
struct FCapsuleShape
{
  FVector Center{};
  decltype( FVector{}.X ) Radius = 0;
  FVector Orientation{};
  decltype( FVector{}.X ) Length = 0;
  FCapsuleShape() = default;
  FCapsuleShape( const FVector& c, decltype( FVector{}.X ) r, const FVector& o, decltype( FVector{}.X ) l )
    : Center( c ), Radius( r ), Orientation( o ), Length( l ) {}
  bool operator==( const FCapsuleShape& o ) const
  {
    return Center == o.Center && std::fabs( Radius - o.Radius ) <= 1e-5 && Orientation == o.Orientation && std::fabs( Length - o.Length ) <= 1e-5;
  }
};

struct FOrientedBox
{
  FVector Center{};
  FVector AxisX{ 1, 0, 0 }, AxisY{ 0, 1, 0 }, AxisZ{ 0, 0, 1 };
  decltype( FVector{}.X ) ExtentX = 1, ExtentY = 1, ExtentZ = 1;
  bool operator==( const FOrientedBox& o ) const
  {
    return Center == o.Center && AxisX == o.AxisX && AxisY == o.AxisY && AxisZ == o.AxisZ
        && std::fabs( ExtentX - o.ExtentX ) <= 1e-5 && std::fabs( ExtentY - o.ExtentY ) <= 1e-5 && std::fabs( ExtentZ - o.ExtentZ ) <= 1e-5;
  }
};

struct FTwoVectors
{
  FVector v1{}, v2{};
  FTwoVectors() = default;
  FTwoVectors( const FVector& a, const FVector& b ) : v1( a ), v2( b ) {}
  bool operator==( const FTwoVectors& o ) const { return v1 == o.v1 && v2 == o.v2; }
};

struct UTexture2D {};
