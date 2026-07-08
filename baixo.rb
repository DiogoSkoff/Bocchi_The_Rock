class Aluno
    attr_accessor :id, :matricula, :nome
    attr_accessor :nota1, :nota2, :media
    attr_accessor :recuperacao, :resultado

    def initialize(id, matricula, nome, nota1, nota2)

        @id = id
        @matricula = matricula
        @nome = nome

        @nota1 = nota1
        @nota2 = nota2

        @recuperacao = nil

        calcular_media

    end

    def calcular_media

        @media = (@nota1 + @nota2) / 2.0

        if @media >= 7
            @resultado = "Aprovado"

        elsif @media >= 4
            @resultado = "Recuperação"

        else
            @resultado = "Reprovado"

        end

    end

end

alunos = []

loop do

    puts
    puts "===== MENU ====="
    puts "1 - Cadastrar aluno"
    puts "2 - Listar alunos"
    puts "3 - Atualizar notas"
    puts "4 - Recuperação"
    puts "5 - Relatório"
    puts "0 - Sair"

    print "Opção: "
    opcao = gets.chomp.to_i

    case opcao

    when 1

        print "Nome: "
        nome = gets.chomp

        print "Matrícula: "
        matricula = gets.chomp

        print "Nota 1: "
        nota1 = gets.chomp.to_f

        print "Nota 2: "
        nota2 = gets.chomp.to_f

        aluno = Aluno.new(
            alunos.length + 1,
            matricula,
            nome,
            nota1,
            nota2
        )

        alunos << aluno

        puts "Aluno cadastrado!"

    when 2

        alunos.each do |aluno|

            puts
            puts "ID: #{aluno.id}"
            puts "Nome: #{aluno.nome}"
            puts "Matrícula: #{aluno.matricula}"
            puts "Média: #{aluno.media}"
            puts "Resultado: #{aluno.resultado}"

        end

    when 3

        print "ID do aluno: "
        id = gets.chomp.to_i

        aluno = alunos.find { |a| a.id == id }

        if aluno

            print "Nova nota 1: "
            aluno.nota1 = gets.chomp.to_f

            print "Nova nota 2: "
            aluno.nota2 = gets.chomp.to_f

            aluno.calcular_media

            puts "Notas atualizadas!"

        else

            puts "Aluno não encontrado."

        end

    when 4

        print "ID do aluno: "
        id = gets.chomp.to_i

        aluno = alunos.find { |a| a.id == id }

        if aluno

            print "Nota da recuperação: "
            aluno.recuperacao = gets.chomp.to_f

            aluno.media = (aluno.media + aluno.recuperacao) / 2

            if aluno.media >= 5
                aluno.resultado = "Aprovado"
            else
                aluno.resultado = "Reprovado"
            end

            puts "Recuperação lançada."

        end

    when 5

        puts
        puts "Total de alunos: #{alunos.length}"

        puts "Aprovados: #{alunos.count { |a| a.resultado == "Aprovado" }}"
        puts "Recuperação: #{alunos.count { |a| a.resultado == "Recuperação" }}"
        puts "Reprovados: #{alunos.count { |a| a.resultado == "Reprovado" }}"

    when 0

        puts "Encerrando..."

        break

    else

        puts "Opção inválida."

    end

end
