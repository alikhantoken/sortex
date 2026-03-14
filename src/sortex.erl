%%% +--------------------------------------------------------------+
%%% | Copyright (c) 2026. All Rights Reserved.                     |
%%% | Author: Tokenov Alikhan, alikhantokenov@gmail.com            |
%%% +--------------------------------------------------------------+

-module(sortex).

-export([
  encode/1, decode/1
]).

-on_load(init/0).

init() ->
  erlang:load_nif(filename:join(code:priv_dir(sortex), "sortex_nif"), 0).

%%% +--------------------------------------------------------------+
%%% |                          Public API                          |
%%% +--------------------------------------------------------------+

%% Encode an Erlang term to a sortable binary.
-spec encode(term()) -> binary().
encode(_Term) ->
  erlang:nif_error(nif_library_not_loaded).

%% Decode a binary produced by encode back to an erlang term.
-spec decode(binary()) -> term().
decode(_Binary) ->
  erlang:nif_error(nif_library_not_loaded).
