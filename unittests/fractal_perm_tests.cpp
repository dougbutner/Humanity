#include <eosio/chain/abi_serializer.hpp>
#include <eosio/chain/authorization_manager.hpp>
#include <eosio/chain/permission_object.hpp>
#include <eosio/testing/tester.hpp>

#include <fc/io/fstream.hpp>
#include <fc/variant_object.hpp>

#include <boost/test/unit_test.hpp>

#include <filesystem>

using namespace eosio::testing;
using namespace eosio;
using namespace eosio::chain;
using namespace fc;

using mvo = fc::mutable_variant_object;

static bool load_core_contract( tester& chain, const name& account, const std::string& stem ) {
#ifdef CHANNEL_CONTRACTS_DIR
   const std::string base = std::string( CHANNEL_CONTRACTS_DIR ) + "/" + stem + "/" + stem;
   if ( !std::filesystem::exists( base + ".wasm" ) || !std::filesystem::exists( base + ".abi" ) )
      return false;
   std::string wasm;
   std::string abi;
   fc::read_file_contents( base + ".wasm", wasm );
   fc::read_file_contents( base + ".abi", abi );
   chain.set_code( account, std::vector<uint8_t>( wasm.begin(), wasm.end() ) );
   chain.set_abi( account, abi );
   return true;
#else
   (void)chain;
   (void)account;
   (void)stem;
   return false;
#endif
}

struct fractal_perm_tester : tester {
   fractal_perm_tester() {
      create_accounts( {"fractal.perm"_n, "dao"_n, "alice"_n, "bob"_n, "carol"_n} );
      produce_block();

      // dao@active must include fractal.perm@ra.code so inline updateauth/setepoch
      // authorized as dao@active can succeed when fractal.perm pushes them.
      authority active = control->get_authorization_manager()
                            .get_permission( {"dao"_n, config::active_name} )
                            .auth.to_authority();
      active.accounts.push_back( permission_level_weight{
         { "fractal.perm"_n, config::eosio_code_name },
         static_cast<weight_type>( active.threshold ) } );
      active.sort_fields();
      set_authority( "dao"_n, config::active_name, active, config::owner_name );
      produce_block();

      core_contracts = load_core_contract( *this, "fractal.perm"_n, "fractal.perm" );
      produce_block();

      if ( core_contracts ) {
         const auto& accnt = control->db().get<account_object, by_name>( "fractal.perm"_n );
         abi_def abi;
         BOOST_REQUIRE_EQUAL( abi_serializer::to_abi( accnt.abi, abi ), true );
         abi_ser.set_abi( std::move( abi ), abi_serializer::create_yield_function( abi_serializer_max_time ) );
      }
   }

   action_result push( const name& act, const name& signer, const variant_object& data ) {
      action a;
      a.account = "fractal.perm"_n;
      a.name    = act;
      a.data    = abi_ser.variant_to_binary( abi_ser.get_action_type( act ), data,
                                             abi_serializer::create_yield_function( abi_serializer_max_time ) );
      return base_tester::push_action( std::move( a ), signer.to_uint64_t() );
   }

   bool           core_contracts = false;
   abi_serializer abi_ser;
};

BOOST_AUTO_TEST_SUITE( fractal_perm_tests )

BOOST_AUTO_TEST_CASE( setelection_adjthreshold_setdecay ) try {
   fractal_perm_tester chain;
   if ( !chain.core_contracts ) {
      BOOST_TEST_MESSAGE( "skip: fractal.perm wasm not built (configure CHANNEL_CONTRACTS_DIR or -DBUILD_CONTRACTS=ON)" );
      return;
   }

   BOOST_REQUIRE( chain.control->is_builtin_activated( builtin_protocol_feature_t::permission_epoch_decay ) );

   const auto before = chain.control->pending_block_time().sec_since_epoch();
   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "setelection"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "perm", "board" )( "parent", "active" )(
                                       "winners", fc::variants{ "carol", "alice", "bob" } )(
                                       "weights", fc::variants{ 1, 3, 2 } )( "threshold", 4 )(
                                       "period_sec", 3600 )( "step", 1 ) ) );
   const auto after = chain.control->head().block_time().sec_since_epoch();

   const auto& board = chain.control->get_authorization_manager().get_permission( {"dao"_n, "board"_n} );
   BOOST_CHECK_EQUAL( board.auth.threshold, 4u );
   BOOST_REQUIRE_EQUAL( board.auth.accounts.size(), 3u );
   BOOST_CHECK_EQUAL( board.auth.accounts[0].permission.actor, "alice"_n );
   BOOST_CHECK_EQUAL( board.auth.accounts[0].weight, 3u );
   BOOST_CHECK_EQUAL( board.auth.accounts[1].permission.actor, "bob"_n );
   BOOST_CHECK_EQUAL( board.auth.accounts[1].weight, 2u );
   BOOST_CHECK_EQUAL( board.auth.accounts[2].permission.actor, "carol"_n );
   BOOST_CHECK_EQUAL( board.auth.accounts[2].weight, 1u );
   BOOST_CHECK_EQUAL( board.epoch.period_sec, 3600u );
   BOOST_CHECK_EQUAL( board.epoch.step, 1u );
   BOOST_CHECK( board.epoch.start_sec >= before );
   BOOST_CHECK( board.epoch.start_sec <= after );

   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "adjthreshold"_n, "dao"_n,
                                    mvo()( "target", "dao" )( "perm", "board" )( "parent", "active" )(
                                       "winners", fc::variants{ "alice", "bob", "carol" } )(
                                       "weights", fc::variants{ 3, 2, 1 } )( "threshold", 4 )( "delta", -1 ) ) );

   const auto& adj = chain.control->get_authorization_manager().get_permission( {"dao"_n, "board"_n} );
   BOOST_CHECK_EQUAL( adj.auth.threshold, 3u );
   BOOST_REQUIRE_EQUAL( adj.auth.accounts.size(), 3u );
   BOOST_CHECK_EQUAL( adj.auth.accounts[0].permission.actor, "alice"_n );
   BOOST_CHECK_EQUAL( adj.auth.accounts[0].weight, 3u );
   BOOST_CHECK_EQUAL( adj.auth.accounts[1].permission.actor, "bob"_n );
   BOOST_CHECK_EQUAL( adj.auth.accounts[1].weight, 2u );
   BOOST_CHECK_EQUAL( adj.auth.accounts[2].permission.actor, "carol"_n );
   BOOST_CHECK_EQUAL( adj.auth.accounts[2].weight, 1u );

   const uint32_t decay_start = 1'700'000'000;
   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "setdecay"_n, "dao"_n,
                                    mvo()( "target", "dao" )( "perm", "board" )( "parent", "active" )(
                                       "period_sec", 7200 )( "step", 2 )( "start_sec", decay_start ) ) );

   const auto& decayed = chain.control->get_authorization_manager().get_permission( {"dao"_n, "board"_n} );
   BOOST_CHECK_EQUAL( decayed.epoch.period_sec, 7200u );
   BOOST_CHECK_EQUAL( decayed.epoch.step, 2u );
   BOOST_CHECK_EQUAL( decayed.epoch.start_sec, decay_start );

   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "setdecay"_n, "dao"_n,
                                    mvo()( "target", "dao" )( "perm", "board" )( "parent", "active" )(
                                       "period_sec", 0 )( "step", 0 )( "start_sec", 0 ) ) );

   const auto& cleared = chain.control->get_authorization_manager().get_permission( {"dao"_n, "board"_n} );
   BOOST_CHECK_EQUAL( cleared.epoch.period_sec, 0u );
   BOOST_CHECK_EQUAL( cleared.epoch.step, 0u );
   BOOST_CHECK_EQUAL( cleared.epoch.start_sec, 0u );
} FC_LOG_AND_RETHROW()

BOOST_AUTO_TEST_CASE( rejects_owner_and_active ) try {
   fractal_perm_tester chain;
   if ( !chain.core_contracts ) {
      BOOST_TEST_MESSAGE( "skip: fractal.perm wasm not built (configure CHANNEL_CONTRACTS_DIR or -DBUILD_CONTRACTS=ON)" );
      return;
   }

   BOOST_REQUIRE_EQUAL( chain.wasm_assert_msg( "cannot replace owner or active" ),
                        chain.push( "setelection"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "perm", "owner" )( "parent", "" )(
                                       "winners", fc::variants{ "alice" } )( "weights", fc::variants{ 1 } )(
                                       "threshold", 1 )( "period_sec", 0 )( "step", 0 ) ) );

   BOOST_REQUIRE_EQUAL( chain.wasm_assert_msg( "cannot replace owner or active" ),
                        chain.push( "setelection"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "perm", "active" )( "parent", "owner" )(
                                       "winners", fc::variants{ "alice" } )( "weights", fc::variants{ 1 } )(
                                       "threshold", 1 )( "period_sec", 0 )( "step", 0 ) ) );
} FC_LOG_AND_RETHROW()

BOOST_AUTO_TEST_CASE( recordround_stores_meeting_and_applies_board ) try {
   fractal_perm_tester chain;
   if ( !chain.core_contracts ) {
      BOOST_TEST_MESSAGE( "skip: fractal.perm wasm not built (configure CHANNEL_CONTRACTS_DIR or -DBUILD_CONTRACTS=ON)" );
      return;
   }

   BOOST_REQUIRE_EQUAL( chain.wasm_assert_msg( "infinity only runs a roundtable" ),
                        chain.push( "recordround"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "procedure", "infinity" )( "format", "election" )(
                                       "group", 0 )( "perm", "board" )( "parent", "active" )(
                                       "winners", fc::variants{ "alice" } )( "weights", fc::variants{ 1 } )(
                                       "threshold", 1 )( "period_sec", 0 )( "step", 0 ) ) );

   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "recordround"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "procedure", "classic" )( "format", "election" )(
                                       "group", 1 )( "perm", "seat" )( "parent", "active" )(
                                       "winners", fc::variants{ "alice" } )( "weights", fc::variants{ 1 } )(
                                       "threshold", 1 )( "period_sec", 0 )( "step", 0 ) ) );
   BOOST_CHECK( chain.control->get_authorization_manager().find_permission( {"dao"_n, "seat"_n} ) == nullptr );

   const auto before = chain.control->pending_block_time().sec_since_epoch();
   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "recordround"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "procedure", "fastclub" )( "format", "top3" )(
                                       "group", 0 )( "perm", "board" )( "parent", "active" )(
                                       "winners", fc::variants{ "alice", "bob", "carol" } )(
                                       "weights", fc::variants{ 1, 1, 1 } )( "threshold", 2 )( "period_sec", 3600 )(
                                       "step", 1 ) ) );
   const auto after = chain.control->head().block_time().sec_since_epoch();

   const auto& board = chain.control->get_authorization_manager().get_permission( {"dao"_n, "board"_n} );
   BOOST_CHECK_EQUAL( board.auth.threshold, 2u );
   BOOST_REQUIRE_EQUAL( board.auth.accounts.size(), 3u );
   BOOST_CHECK_EQUAL( board.epoch.period_sec, 3600u );
   BOOST_CHECK( board.epoch.start_sec >= before );
   BOOST_CHECK( board.epoch.start_sec <= after );

   BOOST_REQUIRE_EQUAL( chain.success(),
                        chain.push( "recordround"_n, "fractal.perm"_n,
                                    mvo()( "target", "dao" )( "procedure", "infinity" )( "format", "roundtable" )(
                                       "group", 0 )( "perm", "" )( "parent", "" )( "winners", fc::variants{} )(
                                       "weights", fc::variants{} )( "threshold", 0 )( "period_sec", 0 )( "step", 0 ) ) );

   vector<char> data = chain.get_row_by_id( "fractal.perm"_n, "dao"_n, "rounds"_n, 0 );
   BOOST_REQUIRE( !data.empty() );
   auto row = chain.abi_ser.binary_to_variant( "round", data, abi_serializer::create_yield_function( tester::abi_serializer_max_time ) );
   BOOST_CHECK_EQUAL( row["procedure"].as_string(), "classic" );
   BOOST_CHECK_EQUAL( row["format"].as_string(), "election" );
   BOOST_CHECK_EQUAL( row["group"].as_uint64(), 1u );

   data = chain.get_row_by_id( "fractal.perm"_n, "dao"_n, "rounds"_n, 2 );
   BOOST_REQUIRE( !data.empty() );
   row = chain.abi_ser.binary_to_variant( "round", data, abi_serializer::create_yield_function( tester::abi_serializer_max_time ) );
   BOOST_CHECK_EQUAL( row["procedure"].as_string(), "infinity" );
   BOOST_CHECK_EQUAL( row["format"].as_string(), "roundtable" );
} FC_LOG_AND_RETHROW()

BOOST_AUTO_TEST_SUITE_END()
