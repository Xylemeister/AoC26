let read_file file = 
  let content = In_channel.with_open_bin file In_channel.input_all  in
  String.split_on_char '\n' content  |> List.filter (fun x -> x <> "") 


let increment table key = 
  let value = match Hashtbl.find_opt table key with 
  | Some n -> n 
  | None -> 0
  in 
  Hashtbl.replace table  key (value + 1);
  table

let fill table =
  Hashtbl.to_seq table
  |> Seq.map (fun (key, value) -> (value, key)) 
  |> List.of_seq

let solve arr = 
  let rec aux arr sol cnt = 
    if cnt = 3 then sol 
    else match arr with 
    | [] -> sol 
    | (x, y)::t -> aux t (sol * y) (cnt+1) 
  in aux arr 1 0

let input = read_file "input.txt" |> List.map int_of_string;;

(* part2 *)
input
|> List.fold_left increment (Hashtbl.create 100) 
|> fill 
|> List.sort compare 
|>  solve 
|> print_int; 
print_newline ();


(* part1 *)
input 
|> List.fold_left increment (Hashtbl.create 100)
|> fill 
|> List.sort (fun a b -> compare b a)
|> solve 
|> print_int;
print_newline ();












