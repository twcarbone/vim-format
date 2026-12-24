function! One() range abort dict
    echo 1
    function! Inner() closure
    endfunction
    retu 2
endfunction

fu! s:Two(...)
    return 1
endf

function! Three(isnot)
    return
endfunction

" TODO (gh-130): Restore trailing commas to some tests, pending #130

function! Four(a)
    echo 1
endfunction

function! Five(a, ...)
    echo 1
    defer Four(2)
endfunction

eval Five(3)

let is = 5

function! Six(a, b = is)
    echo 1
endfunction

call Three(1)
17,+2call Four(1)
delfunction Five
delf! Six
