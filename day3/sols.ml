
let read_file file = 
  let content = In_channel.with_open_bin file In_channel.input_all  in
  String.split_on_char '\n' content  |> List.filter (fun x -> x <> "") 


let process_line idy line= 
  let rec aux idx idy line acc = 
    match line with 
    | [] -> acc 
    | h::t -> 
        let new_acc = 
          if h = '#' then (idx, idy) :: acc 
          else acc 
        in 
        aux (idx + 1) idy t new_acc
   in
   aux 0 idy line []


let process_forest forest = 
  let rec aux idy trees forest = match forest with 
  | [] -> trees  
  | h::t -> aux (idy + 1) ((process_line idy h) @ trees) t  
  in 
  aux 0 [] forest 



let input = read_file  "input.txt";;



