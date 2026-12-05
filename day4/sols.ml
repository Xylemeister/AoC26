

let rec compare_sub a b acc = 
  match a, b with 
  | x::xs, y::ys when x = y -> compare_sub xs ys (x :: acc)
  | '?'::xs, y::ys -> compare_sub xs ys (y :: acc)
  | x::xs, '?'::ys -> compare_sub xs ys (x :: acc)  
  | x::xs, y::ys when x <> y ->  None
  | _ , [] -> Some (List.rev acc)
  | _, _ -> None

let rec check cand rest = 
  let b = List.take (List.length cand) rest in 
  if b = [] then true else 
  match (compare_sub cand b []) with 
  | Some result -> check result (List.drop (List.length cand) rest)
  | None -> false

let solve_sub input = 
  let rec aux cand rest =
    match (check cand rest) with 
    | true -> (List.length cand)
    | false -> 
        match rest with 
        | h::t -> aux (cand @ [h]) t
        | [] -> (List.length cand)
    in 
    match input with 
    | h::t -> aux [h] t
    | [] -> 0

let solve input = 
  input 
  |> String.to_seq
  |> List.of_seq
  |> List.filter (fun x -> x <> '\n')
  |> solve_sub


let read_file file = 
  [In_channel.with_open_bin file In_channel.input_all]  

let input = read_file "input.txt";;

List.map solve input |> List.fold_left (fun acc x -> acc + x) 0 
    |> print_int

